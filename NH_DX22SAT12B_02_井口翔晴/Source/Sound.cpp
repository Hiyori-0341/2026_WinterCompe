#include "Sound.h"

#include <fstream>
#include <cstdint>
#include <algorithm>
#include <utility>

#pragma comment(lib,"xaudio2.lib")

Sound& Sound::Instance()
{
	static Sound instance;
	return instance;
}

Sound::SoundData::~SoundData()
{
	if (voice) voice->DestroyVoice();
}

Sound::~Sound()
{
	UninitSound();
}

/// <summary>
/// 音声エンジンを初期化する。
/// </summary>
/// <returns></returns>
bool Sound::InitSound()
{
	if (m_xAudio2 != nullptr) return true;

	// XAudio2を作成する。
	HRESULT hr = XAudio2Create
	(
		&m_xAudio2,
		0,
		XAUDIO2_DEFAULT_PROCESSOR
	);

	if (FAILED(hr))
	{
		return false;
	}

	hr = m_xAudio2->CreateMasteringVoice(&m_masteringVoice);

	if (FAILED(hr))
	{
		UninitSound();
		return false;
	}

	return true;

}

/// <summary>
/// 音声データと音声エンジンを解放する。
/// </summary>
void Sound::UninitSound()
{
	// データを破棄する前に、各Voiceの参照を終了する。
	m_sounds.clear();

	if (m_masteringVoice != nullptr)
	{
		m_masteringVoice->DestroyVoice();
		m_masteringVoice = nullptr;
	}

	if (m_xAudio2 != nullptr)
	{
		m_xAudio2->Release();
		m_xAudio2 = nullptr;
	}
}

/// <summary>
/// 指定したIDのWAVファイルを読み込む。
/// </summary>
bool Sound::LoadSound(int soundId, const char* fileName)
{
	if (m_xAudio2 == nullptr || soundId < 0 || fileName == nullptr)
	{
		return false;
	}

	// 解析中は再生中のメモリーを書き換えない。
	WAVEFORMATEX loadedFormat{};
	std::vector<BYTE> loadedAudio;
	std::ifstream file(fileName, std::ios::binary);

	if (!file) return false;

	char id[4];
	uint32_t chunkSize;

	// RIFFヘッダーを確認する。
	file.read(id, 4);

	if (!file || std::string(id, 4) != "RIFF")
		return false;

	file.read(reinterpret_cast<char*>(&chunkSize), 4);

	// WAVEヘッダーを確認する。
	file.read(id, 4);
	if (!file || std::string(id, 4) != "WAVE")
	{
		return false;
	}

	bool foundFormat = false;
	bool foundData = false;

	while (file && !(foundFormat && foundData))
	{
		file.read(id, 4);

		if (!file) break;

		file.read(reinterpret_cast<char*>(&chunkSize), 4);

		if (!file) return false;

		if (std::string(id, 4) == "fmt ")
		{
			if (chunkSize < 16) return false;

			loadedFormat = {};

			file.read
			(
				reinterpret_cast<char*>(&loadedFormat),
				std::min<size_t>(chunkSize, sizeof(WAVEFORMATEX))
			);

			if (!file) return false;

			// fmtチャンクの余分なデータを読み飛ばす。
			if (chunkSize > sizeof(WAVEFORMATEX))
			{
				file.seekg
				(
					chunkSize - sizeof(WAVEFORMATEX),
					std::ios::cur
				);
			}

			foundFormat = true;

		}
		else if (std::string(id, 4) == "data")
		{
			loadedAudio.resize(chunkSize);

			file.read
			(
				reinterpret_cast<char*>(loadedAudio.data()),
				chunkSize
			);

			if (!file)
				return false;

			foundData = true;
		}
		else
		{
			file.seekg(chunkSize, std::ios::cur);
		}
		// チャンクサイズが奇数なら、末尾のパディングを読み飛ばす。
		if (chunkSize % 2 != 0)
			file.seekg(1, std::ios::cur);
	}

	if (!foundFormat || !foundData || loadedAudio.empty())
		return false;

    auto sound = std::make_unique<SoundData>();
    sound->audioData = std::move(loadedAudio);
    const HRESULT result = m_xAudio2->CreateSourceVoice(&sound->voice, &loadedFormat);
    if (FAILED(result)) return false;

    // 読み込み成功後に交換し、古いVoiceを破棄してから音声データを解放する。
    m_sounds[soundId] = std::move(sound);
    return true;
}
/// <summary>
/// 指定した音声を先頭から再生する。loopがtrueなら繰り返し再生する。
/// </summary>
void Sound::Play(int soundId, bool loop, float volume)
{
	const auto it = m_sounds.find(soundId);
	if (it == m_sounds.end()) return;
	auto& sound = *it->second;
	if (sound.voice == nullptr || sound.audioData.empty())
		return;

	// 再生位置を先頭に戻す。
	sound.voice->Stop();
	sound.voice->FlushSourceBuffers();

	sound.voice->SetVolume(volume);

	//音量とフェード状態の初期化
	sound.volume = volume;
	sound.isFade = false;
	sound.isFadeOut = false;
	sound.isPauseAfterFade = false;
	sound.isPaused = false;

	XAUDIO2_BUFFER buffer = {};

	buffer.AudioBytes = static_cast<UINT32>(sound.audioData.size());
	buffer.pAudioData = sound.audioData.data();
	buffer.Flags      = XAUDIO2_END_OF_STREAM;


	if (loop)
	{
		buffer.LoopCount = XAUDIO2_LOOP_INFINITE;
	}

	// 再生データを登録する。
	if (SUCCEEDED(sound.voice->SubmitSourceBuffer(&buffer)))
	{
		sound.voice->Start();
	}

}
/// <summary>
/// 指定した音声を停止する。
/// </summary>
void Sound::Stop(int soundId)
{
	const auto it = m_sounds.find(soundId);
	if (it == m_sounds.end()) return;
	auto& sound = *it->second;
	if (sound.voice != nullptr)
	{
		sound.voice->Stop();
		sound.voice->FlushSourceBuffers();
	}

	//フェード状態を解除
	sound.isFade = false;
	sound.isFadeOut = false;
	sound.isPauseAfterFade = false;
	sound.isPaused = false;
}

void Sound::Update(float deltaTime)
{
	for (auto& pair : m_sounds)
	{
		auto& sound = *pair.second;

		// フェード中なら処理をする
		if (!sound.isFade || sound.voice == nullptr)
			continue;

		//経過時間を加算
		sound.fadeElapsed += deltaTime;

		//フェードの進行度計算
		float t = sound.fadeElapsed / sound.fadeTime;

		if (t >= 1.0f)
		{
			t = 1.0f;
		}

		//音量を線形補間
		sound.volume = sound.startVolume + 
			(sound.targetVolume - sound.startVolume) * t;

		//音量を反映
		sound.voice->SetVolume(sound.volume);

		//フェード終了判定
		if (t >= 1.0f)
		{
			if (sound.isFadeOut)
			{
				if (sound.isPauseAfterFade)
				{
					//一時停止
					Pause(pair.first);
				}
				else
				{
					//完全停止
					Stop(pair.first);
				}
			}

			sound.isFade = false;

		}
	}
}

void Sound::FadeIn(int soundId, float time, float volume)
{
	const auto it = m_sounds.find(soundId);
	if (it == m_sounds.end()) return;

	auto& sound = *it->second;

	if (sound.voice == nullptr) return;

	//時間が0以下なら通常再生
	if (time <= 0.0f)
	{
		Play(soundId, true, volume);
		return;
	}

	//音量0でBGMを再生
	Play(soundId, true, 0.0f);

	sound.startVolume = 0.0f;
	sound.targetVolume = volume;

	sound.fadeTime = time;
	sound.fadeElapsed = 0.0f;

	sound.isFade = true;
	sound.isFadeOut = false;
}

void Sound::FadeOut(int soundId, float time, bool pause)
{
	const auto it = m_sounds.find(soundId);
	if (it == m_sounds.end()) return;

	auto& sound = *it->second;

	//時間が0以下なら停止
	if (time <= 0.0f)
	{
		if (pause)
		{
			Pause(soundId);
            } else { Stop(soundId);
		}
		return;
	}

	//現在の音量から0まで下げる
	sound.startVolume = sound.volume;
	sound.targetVolume = 0.0f;

	sound.fadeTime = time;
	sound.fadeElapsed = 0.0f;

	sound.isFade = true;
	sound.isFadeOut = true;

	//フェード後に一時停止するか
	sound.isPauseAfterFade = pause;
}
void Sound::Pause(int soundId)
{

	const auto it = m_sounds.find(soundId);
	if (it == m_sounds.end()) return;

	auto& sound = *it->second;

	if (sound.voice == nullptr) return;

	//音声を一時停止
	if (FAILED(sound.voice->Stop()))return;

	//状態を変更
	sound.isFade = false;
	sound.isFadeOut = false;
	sound.isPauseAfterFade = false;
	sound.isPaused = true;
}

/// <summary>
/// 一時停止した位置から再生する
/// </summary>
void Sound::ResumeFadeIn(int soundId, float time, float volume)
{
	const auto it = m_sounds.find(soundId);
	if (it == m_sounds.end()) return;

	auto& sound = *it->second;

	if (sound.voice == nullptr) return;

	//一時停止中でないなら処理しない
	if (!sound.isPaused) return;

	//時間が0以下なら指定した音量で再開
	if (time <= 0.0f)
	{
		sound.volume = volume;
		sound.voice->SetVolume(volume);

		if (FAILED(sound.voice->Start()))return;

		sound.isPaused = false;
		return;
	}

	//音量を0に設定
	sound.volume = 0.0f;
	sound.voice->SetVolume(0.0f);

	//停止した位置から再生
	if (FAILED(sound.voice->Start())) return;

	sound.isPaused = false;

	//フェードインの設定
	sound.startVolume = 0.0f;
	sound.targetVolume = volume;

	sound.fadeTime = time;
	sound.fadeElapsed = 0.0f;

	sound.isFade = true;
	sound.isFadeOut = false;
	sound.isPauseAfterFade = false;
}
