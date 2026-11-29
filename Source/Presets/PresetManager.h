#pragma once

#include "FactoryPresetData.h"
#include "../Parameters/AbyssalParameters.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <vector>
#include <set>

namespace abyssal {

class PresetManager {
public:
    explicit PresetManager(juce::AudioProcessorValueTreeState& state)
        : apvts(state) {
        presets = createFactoryPresets();
        loadFavorites();
        loadUserPresets();
    }

    int getNumPresets() const noexcept { return static_cast<int>(presets.size()); }
    int getCurrentIndex() const noexcept { return currentIndex; }

    const PresetMetadata& getPreset(int idx) const {
        static PresetMetadata dummy;
        if (idx < 0 || idx >= static_cast<int>(presets.size())) return dummy;
        return presets[static_cast<size_t>(idx)];
    }

    const PresetMetadata& getCurrentPreset() const { return getPreset(currentIndex); }

    juce::StringArray getCategories() const {
        juce::StringArray cats { "All", "Favorites", "Forgotten Darkness", "Medieval Kingdom", "Ancient Fantasy", "Experimental & Extremes", "Old-School Aggressive", "User" };
        return cats;
    }

    std::vector<int> getFilteredIndices(const juce::String& category, const juce::String& searchText) const {
        std::vector<int> result;
        juce::String q = searchText.trim().toLowerCase();
        for (int i = 0; i < static_cast<int>(presets.size()); ++i) {
            const auto& p = presets[static_cast<size_t>(i)];
            if (category == "Favorites" && !p.isFavorite) continue;
            else if (category != "All" && category != "Favorites" && juce::String(p.category) != category) continue;

            if (q.isNotEmpty()) {
                juce::String hay = (juce::String(p.name) + " " + p.category + " " + p.description).toLowerCase();
                if (!hay.contains(q)) continue;
            }
            result.push_back(i);
        }
        return result;
    }

    void loadPreset(int idx) {
        if (idx < 0 || idx >= static_cast<int>(presets.size())) return;
        currentIndex = idx;
        const auto& p = presets[static_cast<size_t>(idx)];
        if (!p.isFactory && idx < static_cast<int>(userTrees.size()) && userTrees[static_cast<size_t>(idx)].isValid()) {
            apvts.replaceState(userTrees[static_cast<size_t>(idx)].createCopy());
            return;
        }
        applyPatchStateToAPVTS(apvts, p.state, p.irIndex);
    }

    void nextPreset(const juce::String& category = "All", const juce::String& searchText = "") {
        auto list = getFilteredIndices(category, searchText);
        if (list.empty()) return;
        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i] == currentIndex) {
                loadPreset(list[(i + 1) % list.size()]);
                return;
            }
        }
        loadPreset(list.front());
    }

    void prevPreset(const juce::String& category = "All", const juce::String& searchText = "") {
        auto list = getFilteredIndices(category, searchText);
        if (list.empty()) return;
        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i] == currentIndex) {
                loadPreset(list[(i + list.size() - 1) % list.size()]);
                return;
            }
        }
        loadPreset(list.back());
    }

    void toggleFavorite(int idx) {
        if (idx < 0 || idx >= static_cast<int>(presets.size())) return;
        auto& p = presets[static_cast<size_t>(idx)];
        p.isFavorite = !p.isFavorite;
        saveFavorites();
    }

    void saveUserPreset(const juce::String& name, const juce::String& description,
                        const AbyssalPatchState& state, int irIdx) {
        auto dir = getUserPresetsDir();
        dir.createDirectory();
        juce::String safe = name.retainCharacters("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 _-").trim();
        if (safe.isEmpty()) safe = "Custom_DungeonMaster";

        auto xml = apvts.copyState().createXml();
        if (xml) {
            xml->setAttribute("presetName", name);
            xml->setAttribute("presetCategory", "User");
            xml->setAttribute("presetDescription", description);
            xml->writeTo(dir.getChildFile(safe + ".xml"));
        }

        PresetMetadata pm;
        pm.name = name.toStdString();
        pm.category = "User";
        pm.author = "User";
        pm.description = description.toStdString();
        pm.isFactory = false;
        pm.irIndex = irIdx;
        pm.state = state;

        // Replace if same name exists in User
        for (size_t i = 0; i < presets.size(); ++i) {
            if (!presets[i].isFactory && presets[i].name == pm.name) {
                presets[i] = pm;
                if (i >= userTrees.size()) userTrees.resize(i + 1);
                userTrees[i] = apvts.copyState().createCopy();
                currentIndex = static_cast<int>(i);
                return;
            }
        }
        presets.push_back(std::move(pm));
        if (userTrees.size() < presets.size()) userTrees.resize(presets.size());
        userTrees[presets.size() - 1] = apvts.copyState().createCopy();
        currentIndex = static_cast<int>(presets.size()) - 1;
    }

    // A/B Comparison support
    void toggleAB() {
        auto currentXml = apvts.copyState();
        if (!hasSlotB) {
            slotBState = currentXml.createCopy();
            hasSlotB = true;
            isSlotB = false;
            return;
        }
        if (!isSlotB) {
            slotAState = currentXml.createCopy();
            apvts.replaceState(slotBState.createCopy());
            isSlotB = true;
        } else {
            slotBState = currentXml.createCopy();
            apvts.replaceState(slotAState.createCopy());
            isSlotB = false;
        }
    }

    void copyAToB() {
        slotBState = apvts.copyState().createCopy();
        hasSlotB = true;
    }

    bool isCurrentlySlotB() const noexcept { return isSlotB; }

private:
    juce::AudioProcessorValueTreeState& apvts;
    std::vector<PresetMetadata> presets;
    std::vector<juce::ValueTree> userTrees;
    int currentIndex = 0;

    juce::ValueTree slotAState, slotBState;
    bool hasSlotB = false;
    bool isSlotB = false;

    static juce::File getUserDataDir() {
        return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
            .getChildFile("ABYSSAL_VST3");
    }

    static juce::File getUserPresetsDir() {
        return getUserDataDir().getChildFile("UserPresets");
    }

    void saveFavorites() {
        auto dir = getUserDataDir();
        dir.createDirectory();
        juce::StringArray favs;
        for (const auto& p : presets) {
            if (p.isFavorite) favs.add(juce::String(p.category) + "::" + juce::String(p.name));
        }
        dir.getChildFile("favorites.txt").replaceWithText(favs.joinIntoString("\n"));
    }

    void loadFavorites() {
        auto f = getUserDataDir().getChildFile("favorites.txt");
        if (!f.existsAsFile()) return;
        juce::StringArray lines;
        f.readLines(lines);
        std::set<juce::String> favSet;
        for (const auto& l : lines) favSet.insert(l.trim());
        for (auto& p : presets) {
            if (favSet.count(juce::String(p.category) + "::" + juce::String(p.name))) {
                p.isFavorite = true;
            }
        }
    }

    void loadUserPresets() {
        auto dir = getUserPresetsDir();
        if (!dir.isDirectory()) return;
        for (const auto& file : dir.findChildFiles(juce::File::findFiles, false, "*.xml")) {
            if (auto xml = juce::XmlDocument::parse(file)) {
                PresetMetadata pm;
                pm.name = xml->getStringAttribute("presetName", file.getFileNameWithoutExtension()).toStdString();
                pm.category = "User";
                pm.author = "User";
                pm.description = xml->getStringAttribute("presetDescription", "Custom User Preset").toStdString();
                pm.isFactory = false;
                juce::AudioProcessorValueTreeState tempState(
                    apvts.processor, nullptr, "TEMP", createParameterLayout()
                );
                // Instead of constructing a temporary APVTS, capture snapshot via replaceState only when loaded;
                // store raw XML file path or parse directly:
                juce::ValueTree vt = juce::ValueTree::fromXml(*xml);
                if (vt.isValid()) {
                    presets.push_back(std::move(pm));
                    userTrees.resize(presets.size());
                    userTrees.back() = vt;
                }
            }
        }
    }
};

} // namespace abyssal
