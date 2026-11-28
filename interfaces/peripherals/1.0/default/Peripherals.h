/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <string>

#include <android-base/logging.h>

#include <vendor/xiaomi_dagu/peripherals/1.0/IPeripherals.h>

namespace vendor {
namespace xiaomi_dagu {
namespace peripherals {
namespace V1_0 {
namespace implementation {

using ::android::sp;
using ::android::hardware::Return;
using ::android::hardware::Void;

// dagu uses the nanosic,803 keyboard controller. Writing _version176x asks the
// controller to refresh the Hall sensor state, which is then reported in the
// "Connected=[x]" string. The sleep pin is active low: 1 wakes the controller
// and 0 puts it to sleep.
#define KEYBOARD_STATUS_PATH "/sys/class/nanodev/nanodev0/_version176x"
#define KEYBOARD_SLEEP_PATH "/sys/class/nanodev/nanodev0/_sleep803x"
#define KEYBOARD_STATUS_QUERY_DELAY_US 50000

#define TOUCH_DEV_PATH "/dev/xiaomi-touch"
#define SET_CUR_VALUE 0
#define TOUCH_STYLUS_MODE 20
#define TOUCH_MAGIC 0x5400
#define TOUCH_IOC_SETMODE (TOUCH_MAGIC + SET_CUR_VALUE)

#ifdef STYLUS_USE_OLD_DRIVER
#define FLAG_STYLUS_ENABLE  1
#define FLAG_STYLUS_DISABLE 0
#else
#define FLAG_STYLUS_ENABLE  0x12
#define FLAG_STYLUS_DISABLE 0x02
#endif

class Peripherals : public IPeripherals {
public:
    Peripherals() : mStylusEnabled(false), mKeyboardEnabled(false) {}

    Return<bool> isStylusEnabled() override;
    Return<bool> setStylusEnable(bool enable) override;
    Return<bool> isKeyboardEnabled() override;
    Return<bool> setKeyboardEnable(bool enable) override;
    Return<bool> isKeyboardConnected() override;

private:
    static bool ReadLine(const char* path, std::string* content);
    static bool WriteString(const char* path, const std::string& content);

    static bool ReadKeyboardConnected();
    static bool WriteKeyboardEnable(bool enable);

    bool mStylusEnabled;
    bool mKeyboardEnabled;
};

}  // namespace implementation
}  // namespace V1_0
}  // namespace peripherals
}  // namespace xiaomi_dagu
}  // namespace vendor
