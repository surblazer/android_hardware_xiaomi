/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <aidl/vendor/lineage/accessories/Accessory.h>
#include <aidl/vendor/lineage/accessories/BnAccessory.h>
#include <aidl/vendor/lineage/accessories/UeventListener.h>
#include <mutex>
#include <optional>
#include <set>
#include <string>

namespace aidl {
namespace vendor {
namespace lineage {
namespace accessories {

/**
 * Xiaomi Smart Pen accessory.
 * The pen is charged by the wireless charger once attached to the device, which also reports
 * its Bluetooth address and battery level.
 * The pen scan of the touch panel is only turned on while the pen is connected over Bluetooth,
 * so that it doesn't get in the way of fingers otherwise.
 */
class XiaomiSmartPen : public Accessory {
  public:
    XiaomiSmartPen();
    XiaomiSmartPen(const Accessory&) = delete;

    ::ndk::ScopedAStatus setEnabled(bool enabled) override;

  private:
    bool mEnabled = true;

    int mBatteryLevel = BatteryInfo::BATTERY_LEVEL_UNKNOWN;
    UeventListener mWirelessListener;

    // Device paths of the pen input devices, i.e. the pen is connected over Bluetooth
    std::set<std::string> mPenInputDevices;
    std::optional<bool> mPenInputEnabled;
    UeventListener mInputListener;

    std::mutex mDataMutex;

    void onInputChanged(const UeventListener::Environment& environment);
    void onWirelessChanged(const std::string& chargeState, const std::string& mac,
                           const std::string& soc);
    void updatePenInputLocked();
    void updateStatus();
};

}  // namespace accessories
}  // namespace lineage
}  // namespace vendor
}  // namespace aidl
