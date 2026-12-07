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
}
