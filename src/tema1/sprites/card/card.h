#pragma once

#include "tema1/utils.h"
#include "tema1/core/scene.h"
#include "tema1/sprites/dice.h"

#include <iostream>

namespace m1 {
    class Card {
    public:
        // hold attribs of card before creating actual object and mesh
        struct Format {
            Format() {} // default *should* do nothing
            Format(std::string name, value::Element elem, int costOrHP, value::CardState type = value::CardState::ACTIVE,
                value::Action act = value::Action::NOTHING, int value = 0, value::Element elem2 = value::Element::NONE):
            name(name), elem(elem), costOrHP(costOrHP), type(type), act(act), value(value), elem2(elem2) {}

            std::string name;
            value::Element elem;
            int costOrHP;
            value::CardState type;
            value::Action act;
            int value;
            value::Element elem2;
        };
        // action that card will do upon being resolved
        struct Action {
            int pid;                // player that did this (for attacks)
            int value;              // value/amount/power etc
            value::Action act;      // type of action
            value::Element elem;    // element (when applicable)
        };

        Card();
       ~Card();
        Card(const std::string &name, value::CardState next, value::CardCost cost, Action action, Scene *scene);
        Card(Format f, Scene *scene);

        std::string      GetName();
        value::CardCost  GetCost();
        value::CardState GetState();
        value::CardState GetNext();
        Action           GetAction();

        virtual void SetCoords(float x, float y);
        void NextState();
        bool DecrementCounter();

        virtual void  Update(float deltaTime);
        virtual Card* OnMousePress(float mouseX, float mouseY);
        virtual void  OnMouseMove(float deltaX, float deltaY);
        virtual void  OnMouseRelease();

    private:
        void RenderMain();
        void RenderSpecial();

    protected:
        Scene *scene;
        
        glm::vec3 pos;
        float rx, ry, rs, opq, randOfftAngle;
        Mesh *base, *timer, *tborder, *counter, *cborder;
        Dice *hcost;
        
        std::string name;
        value::CardState state, next;
        Action act;
        value::CardCost cost;
        int counterValue, timerValue;
        bool amSelected;

        Mesh *elemAtkSymbol, *crossHealShield, *squareShieldBase, *triShieldEnd, *squareDrawCard, *hexDrawDice, *hexDrawBorder;
        Mesh *circleEventEquip, *squareEquipGem, *houseSupport;
        static Mesh *circleStorm, *wispStorm, *triOz, *squMirror, *circMirror2, *triMirror3, *circMirror4, *leafLotus, *heartBloom, *wispBloom;
        static bool meshesCreated;
    };
}