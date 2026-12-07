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

private:
	Sound() = default;
	~Sound();

	// 音ごとのVoiceと、そのVoiceが参照する音声データを所有する。
	struct SoundData
	{
		~SoundData();
		IXAudio2SourceVoice* voice = nullptr;
		std::vector<BYTE> audioData;
	};

	IXAudio2* m_xAudio2 = nullptr;
	IXAudio2MasteringVoice* m_masteringVoice = nullptr;
	std::unordered_map<int, std::unique_ptr<SoundData>> m_sounds;
};
