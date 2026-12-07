#pragma once

#include <xaudio2.h>
#include <memory>
#include <unordered_map>
#include <vector>

class Sound
{
public:
	// 唯一の音声管理インスタンスを取得する。
	static Sound& Instance();

	Sound(const Sound&) = delete;
	Sound& operator=(const Sound&) = delete;
	Sound(Sound&&) = delete;
	Sound& operator=(Sound&&) = delete;

	bool InitSound();
	void UninitSound();

	bool LoadSound(int soundId, const char* fileName);
	void Play(int soundId, bool loop = false, float volume = 1.0f);
	void Stop(int soundId);

	//フェードの更新処理
	void Update(float deltaTime);

	//フェードイン
	void FadeIn(int soundId, float time, float volume = 0.5);

	//フェードアウト
	void FadeOut(int soundId, float time , bool pause = false);

	//一時停止
	void Pause(int soundId);

	//続きから再生
	void ResumeFadeIn(int soundId, float time, float volume = 0.5f);
private:
	Sound() = default;
	~Sound();

	// 音ごとのVoiceと、そのVoiceが参照する音声データを所有する。
	struct SoundData
	{
		~SoundData();
		IXAudio2SourceVoice* voice = nullptr;
		std::vector<BYTE> audioData;

		float volume = 0.5f;           // 現在の音量
		float startVolume = 0.0f;      // 開始時の音量
		float targetVolume = 0.0f;     // 目標の音量
		float fadeTime = 0.0f;         // フェードにかける時間
		float fadeElapsed = 0.0f;      // 経過時間

		bool isFade = false;           // フェード中か
		bool isFadeOut = false;        // フェードアウト中か
		bool isPauseAfterFade = false; //フェードアウト後に一時停止するか
		bool isPaused = false;         //一時停止中か
	};

	IXAudio2* m_xAudio2 = nullptr;
	IXAudio2MasteringVoice* m_masteringVoice = nullptr;
	std::unordered_map<int, std::unique_ptr<SoundData>> m_sounds;
};