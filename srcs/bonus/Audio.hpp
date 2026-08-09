#pragma once

#include <memory>
#include <string>

namespace scop {

// Opt-in music-build playback (miniaudio). PIMPL keeps the ~90k-line miniaudio
// header out of everything that includes this. Failure is non-fatal: if the
// backend or file can't load, the app keeps running silently.
class Audio {
public:
    Audio();
    ~Audio();

    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    // Stream `path` on a loop. Replaces any currently playing sound.
    // Returns false if the engine is down or the file can't be opened.
    bool playLoop(const std::string& path);
    void stop();

    bool ok() const; // true if the audio engine initialized

private:
    struct Impl;
    std::unique_ptr<Impl> _impl;
};

} // namespace scop
