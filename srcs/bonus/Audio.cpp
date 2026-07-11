#include "bonus/Audio.hpp"

#include "miniaudio.h"

#include <iostream>

namespace scop {

struct Audio::Impl {
    ma_engine engine{};
    ma_sound sound{};
    bool engineOk = false;
    bool soundOk = false;
};

Audio::Audio() : _impl(std::make_unique<Impl>()) {
    if (ma_engine_init(nullptr, &_impl->engine) == MA_SUCCESS)
        _impl->engineOk = true;
    else
        std::cerr << "scop: audio disabled (engine init failed)\n";
}

Audio::~Audio() {
    if (_impl->soundOk)
        ma_sound_uninit(&_impl->sound);
    if (_impl->engineOk)
        ma_engine_uninit(&_impl->engine);
}

bool Audio::ok() const {
    return _impl->engineOk;
}

bool Audio::playLoop(const std::string& path) {
    if (!_impl->engineOk)
        return false;
    stop();

    ma_result r = ma_sound_init_from_file(&_impl->engine, path.c_str(),
                                          MA_SOUND_FLAG_STREAM, nullptr, nullptr,
                                          &_impl->sound);
    if (r != MA_SUCCESS) {
        std::cerr << "scop: could not load audio: " << path << "\n";
        return false;
    }
    _impl->soundOk = true;
    ma_sound_set_looping(&_impl->sound, MA_TRUE);
    ma_sound_start(&_impl->sound);
    return true;
}

void Audio::stop() {
    if (_impl->soundOk) {
        ma_sound_stop(&_impl->sound);
        ma_sound_uninit(&_impl->sound);
        _impl->soundOk = false;
    }
}

} // namespace scop
