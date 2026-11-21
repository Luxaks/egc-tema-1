#pragma once

#include "tema1/sprites/card/card.h"

namespace m1 {
    class Hero : public Card {
    public:
        Hero(const std::string &name, value::Element elem, int hp, Scene *scene);

        int GetHP();

        bool Equip(Card* equip);

        void  Update(float deltaTime) override;
        Card* OnMousePress(float mouseX, float mouseY) override;

    private:
        void RenderHero();

    protected:
        int hp, maxHp;
        value::Element elem, applied;
        
        static bool meshesCreated;
        static Mesh *heart, *frozen, *shield, *heroFace;
        static Mesh *gyHair, *gyHorn, *gyBody, *gyDress;
        static Mesh *nlHairF, *nlHairB, *nlBody, *nlDress, *nlChest, *nlHat;
        static Mesh *clHair, *clBody, *clDetail, *clScarf;
        static Mesh *fsHairF, *fsHairB, *fsBody, *fsBow;
        static Mesh *vtHat, *vtHair, *vtBraid, *vtBody, *vtVest, *vtShirt;
        static Mesh *mnHatBase, *mnHatPoint, *mnBraid, *mnBody, *mnStar;
        static Mesh *htHat, *htBraid, *htCrest, *htFlower, *htBody;

        Card* equip;
    };
}
