// SPDX-License-Identifier: MIT
// Copyright (c) 2025 Truesense Srl

#ifndef UWBACTIVEROUNDS
#define UWBACTIVEROUNDS

#include "UWB.hpp"

typedef struct phActiveRoundsConfig
{
    uint8_t roundIndex; // Index of the active round
    uint8_t rangingRole; // Device role in the given round
    uint8_t noofResponders; // No. of responders. Range 1 to 8
    uint8_t *responderMacAddressList; // Responder MAC adresses
    uint8_t responderSlotScheduling; // 0x00: Implicit scheduling, 0x01: responder slots present, as defined in the array below
    uint8_t *responderSlots; // Responder slot index assigned for responder transmissions

} phActiveRoundsConfig_t;

typedef struct phNotActivatedRounds
{
    uint8_t noOfIndex;
    uint8_t indexList[MAX_NO_OF_ACTIVE_RANGING_ROUND];

} phNotActivatedRounds_t;

class UWBActiveRounds {
private:
    phActiveRoundsConfig_t *configs;
    size_t size;
    size_t capacity;  // This is the maximum number of elements the array can hold

public:
    // Constructor with predefined capacity
    UWBActiveRounds(size_t capacity) : size(0), capacity(capacity) {
        configs = new phActiveRoundsConfig_t[capacity];
        memset(configs, 0, sizeof(phActiveRoundsConfig_t) * capacity);
    }

    // Destructor
    ~UWBActiveRounds() {
        for (size_t i = 0; i < size; ++i) {
            delete[] configs[i].responderMacAddressList;
            delete[] configs[i].responderSlots;
        }
        delete[] configs;
    }

    // Add a new configuration to the array
    void addConfig(const phActiveRoundsConfig_t& config) {
        if (size >= capacity) {
            // Capacity limit reached, cannot add more
            return;
        }
        // Deep copy the provided config
        configs[size] = config;
        if (config.responderMacAddressList) {
            configs[size].responderMacAddressList = new uint8_t[config.noofResponders];
            memcpy(configs[size].responderMacAddressList, config.responderMacAddressList, config.noofResponders);
        }
        if (config.responderSlots) {
            configs[size].responderSlots = new uint8_t[config.noofResponders];
            memcpy(configs[size].responderSlots, config.responderSlots, config.noofResponders);
        }
        size++;
    }

    // Access a config element
    phActiveRoundsConfig_t& get(size_t index) {
        if (index < size) {
            return configs[index];
        }
        // Return the first element if index is out of bounds (unsafe alternative to exceptions)
        return configs[0];
    }

    // Get current size of the array
    size_t getSize() const {
        return size;
    }

    phActiveRoundsConfig_t * getConfigs()
    {
        return configs;
    }
};


#endif/* UWBACTIVEROUNDS */
