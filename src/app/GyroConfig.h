#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

// Motion sensors on the virtual DualShock 4.
//
// The accelerometer is converted, not passed through. The controller reports
// 16384 per g and a DualShock 4 reports 8192, so handing the raw value over
// told every reader that the pad sat at 2 g at rest. Emulators that fuse the
// accelerometer into their orientation read that as a constant violent shake:
// a Switch game took any small movement for a flick of the wrist. Fixed, not a
// setting: it is a unit conversion, and nothing wants the wrong unit.
inline constexpr int kAccelDivisor = 2;

// The gyroscope already shares the DualShock 4's unit (about 16 per degree per
// second), so it passes through as it is. What it lacks is any way to tame it:
// a rumble motor shakes the controller faster than a hand ever moves it, and
// a reader takes that buzz for turning — the camera drifts in any game that
// vibrates. These three settings are what a reader would otherwise have to
// offer itself, and most do not.
inline constexpr double kGyroUnitsPerDegree = 16.0;

// Percent of the measured rotation that reaches the game. 100 is unchanged.
inline constexpr uint32_t kGyroSensitivityDefault = 100;
inline constexpr uint32_t kGyroSensitivityMin     = 10;
inline constexpr uint32_t kGyroSensitivityMax     = 300;

// Degrees per second below which rotation is dropped. Radial (over the whole
// rotation, not per axis) and rescaled, so turning does not jump the moment it
// clears the deadzone — the same shape the sticks use. Off by default: a
// profile written before this existed passes the gyro through untouched.
inline constexpr uint32_t kGyroDeadzoneDefault = 0;
inline constexpr uint32_t kGyroDeadzoneMax     = 30;

// Milliseconds of low-pass filtering, which is what removes a motor's buzz
// rather than just its smallest swings. Off by default for the same reason.
inline constexpr uint32_t kGyroSmoothingDefault = 0;
inline constexpr uint32_t kGyroSmoothingMax     = 50;

struct GyroSettings {
    uint32_t sensitivity = kGyroSensitivityDefault;
    uint32_t deadzone    = kGyroDeadzoneDefault;
    uint32_t smoothing   = kGyroSmoothingDefault;

    bool operator==(const GyroSettings& o) const {
        return sensitivity == o.sensitivity && deadzone == o.deadzone
            && smoothing == o.smoothing;
    }
    bool operator!=(const GyroSettings& o) const { return !(*this == o); }
};

inline void ClampGyro(GyroSettings& s) {
    s.sensitivity = (std::clamp)(s.sensitivity, kGyroSensitivityMin, kGyroSensitivityMax);
    s.deadzone    = (std::min)(s.deadzone, kGyroDeadzoneMax);
    s.smoothing   = (std::min)(s.smoothing, kGyroSmoothingMax);
}

// The filter's state, one per virtual pad. Kept apart from the settings so a
// profile change mid-game changes the shape of the output, not its history.
struct GyroFilter {
    double value[3] = { 0.0, 0.0, 0.0 };
    bool   primed   = false;

    void Reset() { value[0] = value[1] = value[2] = 0.0; primed = false; }

    // One sample, already in DualShock 4 axes, through smoothing, deadzone and
    // sensitivity in that order: the deadzone has to judge the motion without
    // the buzz, and the sensitivity must not move where the deadzone sits.
    // `dtSeconds` is the time since the previous sample.
    void Apply(const int16_t in[3], int16_t out[3], const GyroSettings& s, double dtSeconds) {
        if (s.smoothing > 0 && primed) {
            const double tau = s.smoothing / 1000.0;
            const double k   = dtSeconds / (tau + dtSeconds);
            for (int i = 0; i < 3; ++i) value[i] += k * (in[i] - value[i]);
        } else {
            for (int i = 0; i < 3; ++i) value[i] = in[i];
        }
        primed = true;

        double scale = s.sensitivity / 100.0;
        if (s.deadzone > 0) {
            const double mag = std::sqrt(value[0] * value[0] + value[1] * value[1]
                                         + value[2] * value[2]);
            const double dz  = s.deadzone * kGyroUnitsPerDegree;
            scale = (mag <= dz) ? 0.0 : scale * (mag - dz) / mag;
        }
        for (int i = 0; i < 3; ++i) {
            const double v = std::round(value[i] * scale);
            out[i] = static_cast<int16_t>((std::clamp)(v, -32768.0, 32767.0));
        }
    }
};

// Registry and profile storage, shared by the default profile and the per-game
// ones like the sticks' and triggers'. Absent from every profile written before
// this existed, and the defaults make that read back as an untouched gyro.
template <class ReadDw>
inline GyroSettings ReadGyroSettings(ReadDw&& readDw) {
    GyroSettings s;
    s.sensitivity = readDw(L"GyroSensitivity", kGyroSensitivityDefault);
    s.deadzone    = readDw(L"GyroDeadzone",    kGyroDeadzoneDefault);
    s.smoothing   = readDw(L"GyroSmoothing",   kGyroSmoothingDefault);
    ClampGyro(s);
    return s;
}

template <class WriteDw>
inline void WriteGyroSettings(const GyroSettings& s, WriteDw&& writeDw) {
    writeDw(L"GyroSensitivity", s.sensitivity);
    writeDw(L"GyroDeadzone",    s.deadzone);
    writeDw(L"GyroSmoothing",   s.smoothing);
}
