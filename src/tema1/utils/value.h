#pragma once

#include "utils/glm_utils.h"

#include <vector>

namespace value {
    enum Element {
        OMNI,       // omni element is also used for the "matching" element type

        ANEMO,
        GEO,
        ELECTRO,
        DENDRO,
        HYDRO,
        PYRO,
        CRYO,

        NONE,       // none element can also act as enum length, excepting itself
                    // it is also used for the "any" element type

        ENERGY,     // for elemental burst

        EL_LENGTH
    };

    inline Element asElem(int e) { return static_cast<Element>(e); }

    const std::vector<glm::vec3> eColors =
    {
        glm::vec3(0xe1/255.0, 0xdb/255.0, 0xcc/255.0),
        glm::vec3(0x41/255.0, 0xab/255.0, 0x9e/255.0),
        glm::vec3(0xa7/255.0, 0x8f/255.0, 0x49/255.0),
        glm::vec3(0x90/255.0, 0x6e/255.0, 0xa5/255.0),
        glm::vec3(0x82/255.0, 0xa0/255.0, 0x46/255.0),
        glm::vec3(0x4b/255.0, 0x6f/255.0, 0x99/255.0),
        glm::vec3(0xa6/255.0, 0x61/255.0, 0x48/255.0),
        glm::vec3(0x77/255.0, 0xa1/255.0, 0xa1/255.0),
        glm::vec3(0x64/255.0, 0x64/255.0, 0x64/255.0),
    };

    struct CardCost {
        value::Element elem;
        int amnt;
    };

    enum CardState {
        HAND,           // card is in hand

        EVENT,          // card has an immediate effect
        SUPPORT,        // card is played as a support card
        EQUIP,          // card is played as an equipment
        SUMMON,         // card is played as a summon

        INACTIVE,       // card is an inactive character
        ACTIVE,         // card is the active character

        PSEUDO,         // for char attack and skill

        CS_LENGTH
    };

    enum Action {
        NOTHING,        // do nothing

        ATTACK,         // attack opp's active char
        HEAL,           // heal my active char
        SHIELD,         // shield active char
        DRAWC,          // draw cards
        DRAWD,          // roll dice

        GATHER,         // or something like that to manip counters (like gathering dice)

        SKILL,          // for char skill

        ACT_LENGTH
    };

    enum Layer {
        BOARD,
        CARD,
        SELECT,
        DICE,
        ELEMENT,

        LY_LENGTH
    };

    enum GameState {
        TITLE,          // title screen
        CONFIG,         // configure deck
        ROLL,           // roll dice and start round
        TURN,           // play cards during your turn
        RESOLVE,        // resolve card effect (for animation)
        SWITCH,         // resolve turn and switch player
        ENDROUND,       // end round
        ENDGAME,        // end the match

        GS_LENGTH
    };

    enum DmgResult {
        RES_NONE,       // attack has no other effect
        RES_SWIRL,      // attack swirls (apply to other heroes)
        RES_CRYST,      // attack crystallises (grant shield to enemy)
        RES_PIERCE,     // attack pierces (dmg other heroes, but ignore elem)
        RES_SWITCH,     // attack forces switch to next hero
        RES_BLOOM,      // attack spawns a dendro core for the enemy

        RES_LENGTH
    };

    enum AIChoice {
        PLAY_CARD,

        HERO_ATK,
        HERO_SKILL,
        HERO_CHANGE_A,
        HERO_CHANGE_B,

        END_ROUND,

        AI_LENGTH
    };
}
