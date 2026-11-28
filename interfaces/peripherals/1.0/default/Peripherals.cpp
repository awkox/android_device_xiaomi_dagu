/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "Peripherals.h"
#include <fstream>
#include <string>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>

namespace vendor {
namespace xiaomi_dagu {
namespace peripherals {
namespace V1_0 {
namespace implementation {

bool Peripherals::ReadLine(const char* path, std::string* content) {
    std::ifstream file(path);
    if (!file.is_open()) {
        LOG(ERROR) << "Failed to open " << path;
        return false;
    }
    if (!std::getline(file, *content)) {
        LOG(ERROR) << "Failed to read " << path;
        return false;
    }
    return true;
}

bool Peripherals::WriteString(const char* path, const std::string& content) {
    std::ofstream file(path);
    if (!file.is_open()) {
        LOG(ERROR) << "Failed to open " << path;
        return false;
    }
    file << content;
    file.flush();
    if (file.fail()) {
        LOG(ERROR) << "Failed to write " << path;
        return false;
    }
    file.close();
    return true;
}

Return<bool> Peripherals::isStylusEnabled() {
    LOG(INFO) << "isStylusEnabled " << mStylusEnabled;

    return mStylusEnabled;
}

Return<bool> Peripherals::setStylusEnable(bool enable) {
    // No short-circuit on mStylusEnabled: the cache starts false and says
    // nothing about the hardware after this service restarts, so a request
    // has to be written through every time.
    int fd = open(TOUCH_DEV_PATH, O_RDWR);
    if (fd < 0) {
        LOG(ERROR) << "Failed to open " << TOUCH_DEV_PATH;
        return false;
    }

    int flag = enable ? FLAG_STYLUS_ENABLE : FLAG_STYLUS_DISABLE;
    int arg[2] = {TOUCH_STYLUS_MODE, flag};
    if (ioctl(fd, TOUCH_IOC_SETMODE, &arg) < 0) {
        LOG(ERROR) << "Failed to set stylus mode.";
        close(fd);
        return false;
    }
    close(fd);

    LOG(INFO) << "Stylus changed " << enable;
    mStylusEnabled = enable;
    return true;
}

Return<bool> Peripherals::isKeyboardEnabled() {
    LOG(INFO) << "isKeyboardEnabled " << mKeyboardEnabled;

    return mKeyboardEnabled;
}

bool Peripherals::ReadKeyboardConnected() {
    // The nanosic driver only refreshes gHallStatus when userspace asks for it.
    // Xiaomi's keyboardnanoapp HAL is not shipped in LineageOS, so the HAL has
    // to trigger the query itself before reading the status string.
    if (!WriteString(KEYBOARD_STATUS_PATH, "1")) {
        return false;
    }
    usleep(KEYBOARD_STATUS_QUERY_DELAY_US);

    std::string content;
    if (!ReadLine(KEYBOARD_STATUS_PATH, &content)) {
        return false;
    }

    LOG(INFO) << "keyboard state " << content;

    const std::string prefix = "Connected=[";
    const size_t pos = content.find(prefix);
    if (pos == std::string::npos || pos + prefix.size() >= content.size()) {
        LOG(ERROR) << "Unexpected nanosic keyboard state: " << content;
        return false;
    }
    return content[pos + prefix.size()] == '1';
}

bool Peripherals::WriteKeyboardEnable(bool enable) {
    // The sleep pin is active low: 1 wakes the controller and 0 puts it back
    // to sleep.
    return WriteString(KEYBOARD_SLEEP_PATH, enable ? "1" : "0");
}

Return<bool> Peripherals::setKeyboardEnable(bool enable) {
    // Same as setStylusEnable: the cache cannot vouch for the hardware.
    if (!WriteKeyboardEnable(enable)) {
        return false;
    }

    LOG(INFO) << "Keyboard changed " << enable;
    mKeyboardEnabled = enable;
    return true;
}

Return<bool> Peripherals::isKeyboardConnected() {
    return ReadKeyboardConnected();
}

}  // namespace implementation
}  // namespace V1_0
}  // namespace peripherals
}  // namespace xiaomi_dagu
}  // namespace vendor
