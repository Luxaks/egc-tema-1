#pragma once

#include "tema1/sprites/card/card.h"

namespace m1 {
    class Hero : public Card {
    public:
        Hero(const std::string &name, value::Element elem, int hp, Scene *scene);

        int GetHP();
        value::Element GetElem();
        void SetCoords(float x, float y) override;

        std::vector<Card::Action> Attack();     // behaves like 2 regular card actions (my atk + equipment activation)
        Card::Format              Skill();      // has various effects (incl spawning)
        bool                      Equip(Card* equip);

        // internal modifications
        value::DmgResult Damage(value::CardCost dmg);
        void             Heal(int hp);
        void             Shield(int sc);

        void  Update(float deltaTime) override;
        Card* OnMousePress(float mouseX, float mouseY) override;
    
        value::Element applied;
        bool frozen;

    private:
        void RenderHero();

    protected:
        int hp, maxHp, atk, infuseCount, shieldCount;
        value::Element elem;
        bool attacked, healed, reacted, infused;
        std::string reactionTxt; glm::vec3 reactionCol;
        float timePassedA, timePassedH, timePassedR, y0;
        
        static bool meshesCreated;
        static Mesh *heart, *ovrShield, *ovrFrozen, *ovrDead, *ovrX, *heroFace;
        static Mesh *eqAtk, *eqHeal, *eqDraw, *eqRoll;
        static Mesh *elements[value::Element::NONE];    // technically omni is unused

        static Mesh *gyHair, *gyHorn, *gyBody, *gyDress;
        static Mesh *nlHairF, *nlHairB, *nlBody, *nlDress, *nlChest, *nlHat;
        static Mesh *clHair, *clBody, *clDetail, *clScarf;
        static Mesh *fsHairF, *fsHairB, *fsBody, *fsBow;
        static Mesh *vtHat, *vtHair, *vtBraid, *vtBody, *vtVest, *vtShirt;
        static Mesh *mnHatBase, *mnHatPoint, *mnBraid, *mnBody, *mnStar;
        static Mesh *htHat, *htBraid, *htCrest, *htFlower, *htBody;

        Card* equip; Mesh *infuseOutline;
    };
}
