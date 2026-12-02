#ifndef play_sd_wav_h_
#define play_sd_wav_h_

#include "AudioStream.h"
#include "wavHeaderReader.h"

constexpr uint16_t MAX_16BIT_ = 65535;

class SdStream;

#ifndef PLATFORM_IMX
#define MONO_STREAM
#endif

class AudioPlaySdWav : public AudioStream
{
  public:
    AudioPlaySdWav(void)
      : AudioStream(0, NULL)
    {
        begin();
    }

    void begin(void);
    void setSdStream(SdStream* sdStream);
    bool play(const char* filename,
              uint16_t from = 0,
              uint16_t to = MAX_16BIT_,
              float pitchFactor = 1.0f);
    void stop(void);
    virtual void update(void);

  private:
    static constexpr int kOutputChannels = 2;
    static constexpr int kCommonChannelIdx = 0;
    static constexpr int kTargetSamples = 128;
#ifdef MONO_STREAM
    static constexpr int kMaxChannels = 1;
#else
    static constexpr int kMaxChannels = 2;
#endif
    SdStream* sdStream;
    strWavFileHeader wavHeader;
    uint8_t fileType = 0;

    uint32_t currentPosition = 0;
    uint32_t endPosition = 0;
    audio_block_t* block[kMaxChannels];
    // Resampling + pitch input buffer: 128 output samples times the (clamped) input
    // ratio. 8 KB covers up to +48 semitones at 16-bit stereo (4x rate); play()
    // clamps inputRatio to what fits, so playback never goes silent.
    uint8_t buffer[8192 + 1];
    float pitchFactor = 1.0f;
    float inputRatio = 1.0f;
    uint16_t buffer_length;
    uint8_t state;
#ifdef MONO_STREAM
    uint32_t convertAudioData(int16_t* outPtr, uint32_t outputSamples);
#else
    uint32_t convertAudioData(int16_t* outPtr[kMaxChannels], uint32_t outputSamples);
#endif
    int16_t getInputSample(int sampleIdx, uint32_t bytesPerSample, int channel = 0);
};

#endif
