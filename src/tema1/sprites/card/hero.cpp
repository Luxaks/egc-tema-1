#include "tema1/sprites/card/hero.h"

using namespace std;
using namespace m1;

bool Hero::meshesCreated = false;
Mesh *Hero::heart, *Hero::ovrShield, *Hero::ovrFrozen, *Hero::ovrDead, *Hero::ovrX, *Hero::heroFace;
Mesh *Hero::gyHair, *Hero::gyHorn, *Hero::gyBody, *Hero::gyDress;
Mesh *Hero::nlHairF, *Hero::nlHairB, *Hero::nlBody, *Hero::nlDress, *Hero::nlChest, *Hero::nlHat;
Mesh *Hero::clHair, *Hero::clBody, *Hero::clDetail, *Hero::clScarf;
Mesh *Hero::fsHairF, *Hero::fsHairB, *Hero::fsBody, *Hero::fsBow;
Mesh *Hero::vtHat, *Hero::vtHair, *Hero::vtBraid, *Hero::vtBody, *Hero::vtVest, *Hero::vtShirt;
Mesh *Hero::mnHatBase, *Hero::mnHatPoint, *Hero::mnBraid, *Hero::mnBody, *Hero::mnStar;
Mesh *Hero::htHat, *Hero::htBraid, *Hero::htCrest, *Hero::htFlower, *Hero::htBody;
Mesh *Hero::eqAtk, *Hero::eqHeal, *Hero::eqDraw, *Hero::eqRoll;
Mesh *Hero::elements[value::Element::NONE];

Hero::Hero(const std::string &name, value::Element elem, int hp, Scene *scene): Card() {
    this->name  = name;
    this->elem  = elem;
    this->scene = scene;
    this->maxHp = this->hp = hp;

    state = value::CardState::INACTIVE;
    next  = value::CardState::ACTIVE;
    equip = nullptr;

    applied = value::Element::NONE;
    attacked = healed = infused = reacted = frozen = false;
    shieldCount = 0;

    infuseOutline = mesh::CreatePoly(4, pos.z + 0.01, value::eColors[elem], false);
    infuseCount = 0; atk = 2;
    if (name == "Mona") {
        atk = 1; infused = true;
    }

    hcost = new Dice(elem, scene);
    hcost->SetSize(10);

    //  create meshes statically cause there is no need to make multiple copies
    // just make sure you dont overwrite them since that defeats the whole purpose
    if (!meshesCreated) {
        meshesCreated = true;

        heart    = mesh::CreateHeart(pos.z + 0.95, glm::vec3(0x96/255.0, 0x32/255.0, 0x54/255.0), true);
        heroFace = mesh::CreatePoly(16, pos.z + 0.2, glm::vec3(0xff/255.0, 0xed/255.0, 0xc5/255.0), true);
        
        ovrShield = mesh::CreatePoly(6, pos.z + 0.9, glm::vec3(0xfe/255.0, 0xfe/255.0, 0xca/255.0), true);
        ovrFrozen = mesh::CreateRounded(pos.z + 0.9, glm::vec3(0x5f/255.0, 0xa4/255.0, 0xd5/255.0), true);
        ovrDead   = mesh::CreateRounded(pos.z + 0.9, glm::vec3(0x66/255.0, 0x66/255.0, 0x66/255.0), true);
        ovrX      = mesh::CreateCross(pos.z + 0.91,  glm::vec3(0xa6/255.0, 0x44/255.0, 0x40/255.0), true);

        eqAtk  = mesh::CreatePoly(3, pos.z + 0.1, value::eColors[value::Element::NONE], true);
        eqHeal = mesh::CreateCross(  pos.z + 0.1, value::eColors[value::Element::NONE], true);
        eqDraw = mesh::CreatePoly(4, pos.z + 0.1, value::eColors[value::Element::NONE], true);
        eqRoll = mesh::CreatePoly(6, pos.z + 0.1, value::eColors[value::Element::NONE], true);

        for (int e = value::Element::ANEMO; e < value::Element::NONE; e++)
            elements[e] = mesh::CreateElement(value::asElem(e), pos.z + 0.2);

        {   // GANYU
            gyBody  = mesh::CreatePoly(4, pos.z + 0.2,  glm::vec3(0x6d/255.0, 0x51/255.0, 0x5a/255.0), true);
            gyHair  = mesh::CreatePoly(3, pos.z + 0.3,  glm::vec3(0xd5/255.0, 0xe4/255.0, 0xf8/255.0), true);
            gyHorn  = mesh::CreatePoly(3, pos.z + 0.25, glm::vec3(0xc3/255.0, 0x4d/255.0, 0x54/255.0), true);
            gyDress = mesh::CreatePoly(3, pos.z + 0.25, glm::vec3(0xf8/255.0, 0xf7/255.0, 0xf8/255.0), true);
        }

        {   // NOELLE
            nlHairF = mesh::CreateSemi(16, pos.z + 0.3,  glm::vec3(0xd1/255.0, 0xcd/255.0, 0xde/255.0), true);
            nlHairB = mesh::CreatePoly(4,  pos.z + 0.15, glm::vec3(0xd1/255.0, 0xcd/255.0, 0xde/255.0), true);
            nlBody  = mesh::CreatePoly(3,  pos.z + 0.16, glm::vec3(0xc4/255.0, 0x2a/255.0, 0x5e/255.0), true);
            nlDress = mesh::CreatePoly(3,  pos.z + 0.17, glm::vec3(0x2a/255.0, 0x29/255.0, 0x2e/255.0), true);
            nlChest = mesh::CreatePoly(4,  pos.z + 0.18, glm::vec3(0xfa/255.0, 0xf8/255.0, 0xf4/255.0), true);
            nlHat   = mesh::CreatePoly(5,  pos.z + 0.31, glm::vec3(0xfa/255.0, 0xf8/255.0, 0xf4/255.0), true);
        }

        {   // COLLEI
            clHair   = mesh::CreatePoly(3, pos.z + 0.3, glm::vec3(0xbf/255.0, 0xce/255.0, 0x74/255.0), true);
            clBody   = mesh::CreatePoly(4, pos.z + 0.2, glm::vec3(0x49/255.0, 0x3e/255.0, 0x3e/255.0), true);
            clDetail = mesh::CreatePoly(4, pos.z + 0.3, glm::vec3(0x7b/255.0, 0x7f/255.0, 0x37/255.0), true);
            clScarf  = mesh::CreatePoly(4, pos.z + 0.2, glm::vec3(0xff/255.0, 0xde/255.0, 0x81/255.0), true);
        }

        {   // FISCHL
            fsHairF = mesh::CreatePoly(3, pos.z + 0.3,   glm::vec3(0xf9/255.0, 0xdd/255.0, 0xad/255.0), true);
            fsHairB = mesh::CreatePoly(4, pos.z + 0.15,  glm::vec3(0xf9/255.0, 0xdd/255.0, 0xad/255.0), true);
            fsBody  = mesh::CreatePoly(4, pos.z + 0.16,  glm::vec3(0x4e/255.0, 0x3d/255.0, 0x43/255.0), true);
            fsBow   = mesh::CreateHourglass(pos.z + 0.2, glm::vec3(0xbf/255.0, 0x7a/255.0, 0xfb/255.0), true);
        }

        {   // VENTI
            vtHat   = mesh::CreatePoly(16, pos.z + 0.15,  glm::vec3(0x2c/255.0, 0x9d/255.0, 0x81/255.0), true);
            vtHair  = mesh::CreatePoly(3,  pos.z + 0.3,   glm::vec3(0x19/255.0, 0x22/255.0, 0x33/255.0), true);
            vtBraid = mesh::CreatePoly(4,  pos.z + 0.18,  glm::vec3(0x19/255.0, 0x22/255.0, 0x33/255.0), true);
            vtBody  = mesh::CreatePoly(4,  pos.z + 0.16,  glm::vec3(0x3d/255.0, 0xa0/255.0, 0x84/255.0), true);
            vtShirt = mesh::CreatePoly(16, pos.z + 0.165, glm::vec3(1), true);
            vtVest  = mesh::CreatePoly(3,  pos.z + 0.17,  glm::vec3(0x4b/255.0, 0x36/255.0, 0x23/255.0), true);

            // pretty braid ends :3
            vtBraid->vertices[2].color = glm::vec3(0x1a/255.0, 0xa6/255.0, 0xd7/255.0);
            vtBraid->vertices[3].color = glm::vec3(0x1a/255.0, 0xa6/255.0, 0xd7/255.0);
            vtBraid->InitFromData(vtBraid->vertices, vtBraid->indices);
        }

        {   // MONA
            mnHatBase  = mesh::CreatePoly(16, pos.z + 0.21, glm::vec3(0x61/255.0, 0x48/255.0, 0x8a/255.0), true);
            mnHatPoint = mesh::CreatePoly(3, pos.z + 0.22,  glm::vec3(0x61/255.0, 0x48/255.0, 0x8a/255.0), true);
            mnBraid    = mesh::CreateRounded(pos.z + 0.17,  glm::vec3(0x50/255.0, 0x4a/255.0, 0x60/255.0), true);
            mnBody     = mesh::CreatePoly(4, pos.z + 0.18,  glm::vec3(0x61/255.0, 0x48/255.0, 0x8a/255.0), true);
            mnStar     = mesh::CreateEnergy(pos.z + 0.19);

            mnHatPoint->vertices[0].color = glm::vec3(0xa6/255.0, 0x31/255.0, 0x42/255.0);
            mnHatPoint->InitFromData(mnHatPoint->vertices, mnHatPoint->indices);
        }

        {   // HU TAO
            htHat = mesh::CreatePoly(4, pos.z + 0.21,    glm::vec3(0x36/255.0, 0x22/255.0, 0x1b/255.0), true);
            htBraid = mesh::CreateRounded(pos.z + 0.17,  glm::vec3(0x67/255.0, 0x49/255.0, 0x4b/255.0), true);
            htCrest = mesh::CreatePoly(4, pos.z + 0.22,  glm::vec3(0xe9/255.0, 0xc0/255.0, 0x7e/255.0), true);
            htFlower = mesh::CreatePoly(5, pos.z + 0.22, glm::vec3(0xf3/255.0, 0x3e/255.0, 0x23/255.0), true);
            htBody = mesh::CreatePoly(4, pos.z + 0.18,   glm::vec3(0x36/255.0, 0x22/255.0, 0x1b/255.0), true);
        }
    }
}

int Hero::GetHP() { return hp; }
value::Element Hero::GetElem() { return elem; }

void Hero::SetCoords(float x, float y) {
    pos.x = x;
    y0    = y;
};

bool Hero::Equip(Card* equip) {
    if (this->equip != nullptr)
        return false;

    this->equip = equip;
    return true;
}

vector<Card::Action> Hero::Attack() {
    vector<Card::Action> ret = {
        { 0, atk, value::Action::ATTACK, infused ? elem : value::Element::NONE }
    };

    if (equip != nullptr)
        ret.push_back(equip->GetAction());

    // mona is perma infused, rest are skill based
    if (name != "Mona") {
        if (infused)          infuseCount--;
        if (infuseCount == 0) infused = false;
    }

    printf("%s used their attack\n", name.c_str());
    attacked = true;
    return ret;
}

Card::Format Hero::Skill() {
    Card::Format ret;

    if (name == "Venti")
        ret = Card::Format(
            "Stormzone", value::Element::NONE, 0, value::CardState::SUMMON,
            value::Action::ATTACK, 2, value::Element::ANEMO
        );

    if (name == "Noelle") {
        infused = true; infuseCount = 2;
        ret = Card::Format(
            "Breastplate", value::Element::NONE, 0, value::CardState::EVENT,
            value::Action::SHIELD, 2
        );
    }

    if (name == "Fischl")
        ret = Card::Format(
            "Oz", value::Element::NONE, 0, value::CardState::SUMMON,
            value::Action::ATTACK, 1, value::Element::ELECTRO
        );

    if (name == "Collei")
        ret = Card::Format(
            "Floral Brush", value::Element::NONE, 0, value::CardState::EVENT,
            value::Action::ATTACK, 3, value::Element::DENDRO
        );

    if (name == "Mona")
        ret = Card::Format(
            "Reflection", value::Element::NONE, 0, value::CardState::SUMMON,
            value::Action::ATTACK, 2, value::Element::HYDRO
        );

    if (name == "Hu Tao") {
        infused = true; infuseCount = 2;
        ret = Card::Format(
            "Paramita Papilio", value::Element::NONE, 0, value::CardState::EVENT,
            value::Action::ATTACK, 1, value::Element::PYRO
        );
    }

    if (name == "Ganyu") {
        infused = true; infuseCount = 3;
        ret = Card::Format(
            "Ice Lotus", value::Element::NONE, 0, value::CardState::SUMMON,
            value::Action::HEAL, 1
        );
    }

    printf("%s used their skill\n", name.c_str());
    return ret;
}

void Hero::Heal(int hp) {
    this->hp   += hp;
    healed      = true;
    timePassedH = 0;
}

void Hero::Shield(int sc) {
    shieldCount += sc;
    printf("%s has %d shield\n", name.c_str(), shieldCount);
}

value::DmgResult Hero::Damage(value::CardCost dmg) {
    value::DmgResult res = value::DmgResult::RES_NONE;

    if (shieldCount > 0) {
        dmg.amnt -= shieldCount / 4 + 1;
        shieldCount--;
    }

    // if you blocked all damage, dont do anything
    // (not a reaction per se, but use the mechanism to display this)
    if (dmg.amnt <= 0) {
        reacted     = true;
        reactionTxt = "Blocked";
        reactionCol = value::eColors[value::Element::GEO];
        timePassedR = 0;
        return res;
    }

    hp -= dmg.amnt;
    timePassedA = 0;

    printf("%s received ", name.c_str());

    // when frozen:
    if (frozen) {
    // receiving phys or pyro = unfrozen, at the cost of one extra tick of dmg
        if (dmg.elem == value::Element::NONE || dmg.elem == value::Element::PYRO) {
            hp--;
            reacted     = true;
            frozen      = false;
            reactionTxt = "Break";
            printf("freeze breaking");
        }
    // otherwise just receive the dmg *without* applying the new elem
    // (frozen is its own kind of "application")
    }

    // therefore, apply only when not frozen AND when nothing else applied
    else if (applied == value::Element::NONE)
        applied = dmg.elem;

    // if something *is* applied, try to react
    else switch (dmg.elem) {
    case value::Element::ANEMO:
        reacted     = true;
        reactionTxt = "Swirl";
        res         = value::DmgResult::RES_SWIRL;
        printf("Anemo");
        break;
    case value::Element::GEO:
        hp--;
        reacted     = true;
        reactionTxt = "Crystallize";
        res         = value::DmgResult::RES_CRYST;
        printf("Geo");
        break;
    case value::Element::ELECTRO:
        if (applied == value::Element::HYDRO || applied == value::Element::CRYO) {
            hp--;
            reacted     = true;
            reactionTxt = applied == value::Element::HYDRO ? "Electro-Charged" : "Superconduct";
            res         = value::DmgResult::RES_PIERCE;
        }
        if (applied == value::Element::DENDRO || applied == value::Element::PYRO) {
            hp -= 2;
            reacted     = true;
            reactionTxt = applied == value::Element::DENDRO ? "Quicken" : "Overloaded";
            res         = value::DmgResult::RES_SWITCH;
        }
        printf("Electro");
        break;
    case value::Element::DENDRO:
        if (applied == value::Element::ELECTRO) {
            hp -= 2;
            reacted     = true;
            reactionTxt = "Quicken";
            res         = value::DmgResult::RES_SWITCH;
        }
        if (applied == value::Element::HYDRO) {
            reacted     = true;
            reactionTxt = "Bloom";
            res         = value::DmgResult::RES_BLOOM;
        }
        if (applied == value::Element::PYRO) {
            hp--;
            reacted     = true;
            reactionTxt = "Burning";
        }
        printf("Dendro");
        break;
    case value::Element::HYDRO:
        if (applied == value::Element::ELECTRO) {
            hp--;
            reacted     = true;
            reactionTxt = "Electro-Charged";
            res         = value::DmgResult::RES_PIERCE;
        }
        if (applied == value::Element::DENDRO) {
            reacted     = true;
            reactionTxt = "Bloom";
            res         = value::DmgResult::RES_BLOOM;
        }
        if (applied == value::Element::PYRO) {
            hp -= 2;
            reacted     = true;
            reactionTxt = "Vaporize";
        }
        if (applied == value::Element::CRYO) {
            reacted     = true;
            frozen      = true;
            reactionTxt = "Frozen";
        }
        printf("Hydro");
        break;
    case value::Element::PYRO:
        if (applied == value::Element::ELECTRO) {
            hp -= 2;
            reacted     = true;
            reactionTxt = "Overloaded";
            res         = value::DmgResult::RES_SWITCH;
        }
        if (applied == value::Element::DENDRO) {
            hp--;
            reacted     = true;
            reactionTxt = "Burning";
        }
        if (applied == value::Element::HYDRO) {
            hp -= 2;
            reacted     = true;
            reactionTxt = "Vaporize";
        }
        if (applied == value::Element::CRYO) {
            hp -= 2;
            reacted     = true;
            reactionTxt = "Melt";
        }
        printf("Pyro");
        break;
    case value::Element::CRYO:
        if (applied == value::Element::ELECTRO) {
            hp--;
            reacted     = true;
            reactionTxt = "Superconduct";
            res         = value::DmgResult::RES_PIERCE;
        }
        if (applied == value::Element::HYDRO) {
            reacted     = true;
            frozen      = true;
            reactionTxt = "Frozen";
        }
        if (applied == value::Element::PYRO) {
            hp -= 2;
            reacted     = true;
            reactionTxt = "Melt";
        }
        printf("Cryo");
        break;
    default:
        printf("Physical");
        break;
    }

    printf(" damage\n");

    // die: frozen is useless
    if (hp < 0) {
        hp = 0;
        frozen = false;
    }

    // clear status and set up reaction text
    if (reacted) {
        applied     = value::Element::NONE;
        if (dmg.elem == value::Element::NONE) dmg.elem = value::Element::OMNI;
        reactionCol = value::eColors[dmg.elem];
        timePassedR = 0;
        printf("%s suffered the %s reaction!\n", name.c_str(), reactionTxt.c_str());
    }

    // clear if dead, or if element cannot be applied
    if (applied == value::Element::ANEMO || applied == value::Element::GEO || hp == 0)
        applied = value::Element::NONE;

    return res;
}

void Hero::RenderHero() {
    scene->GRenderMesh(heroFace, transform::Translate(pos.x, pos.y + 20) * transform::Scale(15,15));

    // i know this is terrible programming but realistically it's not much different from using a dict
    if (name == "Ganyu") {
        scene->GRenderMesh(gyBody, transform::Translate(pos.x, pos.y - 10) * transform::Scale(15,25));
        scene->GRenderMesh(gyHair, transform::Translate(pos.x - 10, pos.y + 25) * transform::Rotate(RADIANS(-105)) * transform::Scale(25,10));
        scene->GRenderMesh(gyHair, transform::Translate(pos.x + 10, pos.y + 25) * transform::Rotate(RADIANS(-75)) * transform::Scale(25,10));
        scene->GRenderMesh(gyHorn, transform::Translate(pos.x - 12, pos.y + 30) * transform::Rotate(RADIANS(135)) * transform::Scale(15,10));
        scene->GRenderMesh(gyHorn, transform::Translate(pos.x + 12, pos.y + 30) * transform::Rotate(RADIANS(45)) * transform::Scale(15,10));
        scene->GRenderMesh(gyDress, transform::Translate(pos.x, pos.y - 15) * transform::Rotate(RADIANS(-90)) * transform::Scale(20,15));
    }

    if (name == "Noelle") {
        scene->GRenderMesh(nlHairF, transform::Translate(pos.x, pos.y + 22) * transform::Scale(18,17));
        scene->GRenderMesh(nlHairB, transform::Translate(pos.x, pos.y + 16) * transform::Scale(22,20) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(nlBody, transform::Translate(pos.x, pos.y - 10) * transform::Scale(20,30) * transform::Rotate(RADIANS(90)));
        scene->GRenderMesh(nlDress, transform::Translate(pos.x, pos.y - 3) * transform::Scale(15,22) * transform::Rotate(RADIANS(90)));
        scene->GRenderMesh(nlChest, transform::Translate(pos.x, pos.y - 5) * transform::Scale(8,12) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(nlHat, transform::Translate(pos.x, pos.y + 36) * transform::Scale(10,5) * transform::Rotate(RADIANS(90)));
    }
    
    if (name == "Collei") {
        scene->GRenderMesh(clBody, transform::Translate(pos.x, pos.y - 10) * transform::Scale(15,25));
        scene->GRenderMesh(clHair, transform::Translate(pos.x - 10, pos.y + 25) * transform::Rotate(RADIANS(-105)) * transform::Scale(25,10));
        scene->GRenderMesh(clHair, transform::Translate(pos.x + 10, pos.y + 25) * transform::Rotate(RADIANS(-75)) * transform::Scale(25,10));
        scene->GRenderMesh(clScarf, transform::Translate(pos.x + 10, pos.y - 8) * transform::Rotate(RADIANS(25)) * transform::Scale(5,20));
        scene->GRenderMesh(clDetail, transform::Translate(pos.x, pos.y - 2) * transform::Scale(9,4) * transform::Rotate(RADIANS(45)));
    }

    if (name == "Fischl") {
        scene->GRenderMesh(fsHairF,
            transform::Translate(pos.x + 5, pos.y + 28) * transform::Scale(1.6, 1.4)
          * transform::Shear(RADIANS(130), RADIANS(90)) * transform::Rotate(RADIANS(-90))
          * transform::Scale(10, 10)
        );
        scene->GRenderMesh(fsHairF, transform::Translate(pos.x - 12, pos.y + 28) * transform::Rotate(RADIANS(-120)) * transform::Scale(12,8));
        scene->GRenderMesh(fsHairF, transform::Translate(pos.x + 12, pos.y + 28) * transform::Rotate(RADIANS(-60)) * transform::Scale(12,8));
        scene->GRenderMesh(fsHairB, transform::Translate(pos.x, pos.y + 12) * transform::Scale(22,25) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(fsBody, transform::Translate(pos.x, pos.y - 10) * transform::Scale(15,25));
        scene->GRenderMesh(fsBow, transform::Translate(pos.x, pos.y - 3) * transform::Scale(6,6) * transform::Rotate(RADIANS(90)));
    }

    if (name == "Venti") {
        scene->GRenderMesh(vtHat, transform::Translate(pos.x, pos.y + 32) * transform::Scale(16,12));
        scene->GRenderMesh(vtHair,
            transform::Translate(pos.x - 10, pos.y + 29) * transform::Shear(RADIANS(60), RADIANS(90))
          * transform::Rotate(RADIANS(-90)) * transform::Scale(12,10)
        );
        scene->GRenderMesh(vtHair,
            transform::Translate(pos.x + 10, pos.y + 29) * transform::Shear(RADIANS(120), RADIANS(90))
          * transform::Rotate(RADIANS(-90)) * transform::Scale(12,10));
        scene->GRenderMesh(vtBraid, transform::Translate(pos.x - 12, pos.y + 8) * transform::Scale(3,14) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(vtBraid, transform::Translate(pos.x + 12, pos.y + 8) * transform::Scale(3,14) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(vtBody, transform::Translate(pos.x, pos.y - 10) * transform::Scale(15,25));
        scene->GRenderMesh(vtVest, transform::Translate(pos.x, pos.y - 15) * transform::Rotate(RADIANS(-90)) * transform::Scale(20,15));
        scene->GRenderMesh(vtShirt, transform::Translate(pos.x, pos.y - 5) * transform::Scale(8,8));
    }

    if (name == "Mona") {
        scene->GRenderMesh(mnHatBase, transform::Translate(pos.x, pos.y + 32) * transform::Scale(24,8));
        scene->GRenderMesh(mnHatPoint,
            transform::Translate(pos.x + 6, pos.y + 40) * transform::Shear(RADIANS(65), RADIANS(90))
          * transform::Rotate(RADIANS(90)) * transform::Scale(20,15)
        );
        scene->GRenderMesh(mnBraid,
            transform::Translate(pos.x - 13, pos.y + 12) * transform::Rotate(RADIANS(90))
          * transform::Scale(30,5) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(mnBraid,
            transform::Translate(pos.x + 13, pos.y + 12) * transform::Rotate(RADIANS(90))
          * transform::Scale(30,5) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(mnBody, transform::Translate(pos.x, pos.y - 10) * transform::Scale(15,25));
        scene->GRenderMesh(mnStar, transform::Translate(pos.x, pos.y - 5) * transform::Scale(8,8));
    }

    if (name == "Hu Tao") {
        scene->GRenderMesh(htHat, transform::Translate(pos.x, pos.y + 36) * transform::Scale(24,12) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(htHat, transform::Translate(pos.x, pos.y + 30) * transform::Scale(30,4) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(htBraid,
            transform::Translate(pos.x - 13, pos.y + 12) * transform::Rotate(RADIANS(90))
          * transform::Scale(30,5) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(htBraid,
            transform::Translate(pos.x + 13, pos.y + 12) * transform::Rotate(RADIANS(90))
          * transform::Scale(30,5) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(htCrest, transform::Translate(pos.x, pos.y + 36) * transform::Scale(5,5) * transform::Rotate(RADIANS(45)));
        scene->GRenderMesh(htFlower, transform::Translate(pos.x + 15, pos.y + 36) * transform::Rotate(RADIANS(80)) * transform::Scale(5,5));
        scene->GRenderMesh(htBody, transform::Translate(pos.x, pos.y - 10) * transform::Scale(15,25));
    }
}

void Hero::Update(float deltaTime) {
    pos.y = y0;
    if (attacked) {
        timePassedA += deltaTime;
        pos.y += 40 * exp( -pow(8 * (timePassedA - 0.2), 4) );
        if (timePassedA >= 0.6) attacked = false;
    }

    float cx = pos.x - rx * 0.75;
    float cy = pos.y + ry * 0.65 + 5;

    scene->GRenderMesh(base,
        transform::Translate(pos.x, pos.y)
      * transform::Scale(rx, ry)
      * transform::Rotate(RADIANS(45))
    );
    if (infused) scene->GRenderMesh(infuseOutline,
        transform::Translate(pos.x, pos.y)
      * transform::Scale(rx - 2, ry - 3)
      * transform::Rotate(RADIANS(45))
    );

    scene->GRenderMesh(heart, transform::Translate(cx,cy) * transform::Scale(5,5));

    scene->GRenderText(Fonts::WENHEI, to_string(hp),
        baseResX * cx / meshResX - (hp < 10 ? 6 : 12),
        baseResY * (meshResY - cy) / meshResY - 6,
    2, glm::vec3(1));

    hcost->SetCoords(pos.x + pos.x - cx, pos.y + pos.y - cy);
    hcost->Update(deltaTime);

    if (applied != value::Element::NONE) scene->GRenderMesh(
        elements[applied],
        transform::Translate(pos.x, pos.y + 70)
      * transform::Scale(10,10)
    );

    RenderHero();

    if (equip != nullptr) {
        Mesh *eqSym; value::Action act = equip->GetAction().act;
        switch (act) {
        case value::Action::ATTACK:
            eqSym = eqAtk;
            break;
        case value::Action::HEAL:
            eqSym = eqHeal;
            break;
        case value::Action::DRAWC:
            eqSym = eqDraw;
            break;
        case value::Action::DRAWD:
            eqSym = eqRoll;
            break;
        default:
            printf("whar\n");
            break;
        }
        scene->GRenderMesh(eqSym,
            transform::Translate(pos.x - rx * 0.45, pos.y - ry * 0.55)
          * transform::Scale(10,10)
          * transform::Rotate(RADIANS(act == value::Action::DRAWC ? 45 : 90))
        );
    }

    if (frozen) scene->GRenderMesh(ovrFrozen,
        transform::Translate(pos.x, pos.y)
      * transform::Scale(rx + 0.1, ry + 0.1)
      * transform::Rotate(RADIANS(45))
    , 0, 0.7);

    if (shieldCount > 0) scene->GRenderMesh(ovrShield,
        transform::Translate(pos.x, pos.y)
      * transform::Scale(55, 70)
      * transform::Rotate(RADIANS(90))
    , 0, 0.7);

    if (hp == 0) {
        scene->GRenderMesh(ovrDead,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(rx + 0.1, ry + 0.1)
          * transform::Rotate(RADIANS(45))
        , 0, 0.7);
        scene->GRenderMesh(ovrX,
            transform::Translate(pos.x, pos.y)
          * transform::Scale(20,20)
          * transform::Rotate(RADIANS(45))
        );
    }

    if (reacted) {
        timePassedR += deltaTime;
        if (timePassedR >= 1) reacted = false;
        scene->GRenderText(Fonts::WENHEI, reactionTxt,
            baseResX * pos.x / meshResX - 50,
            baseResY * (meshResY - y0) / meshResY - timePassedR * 100 - 20,
        2, reactionCol);
    }
}

Card* Hero::OnMousePress(float mouseX, float mouseY) {
    Card *ret = nullptr;
    float px0 = (pos.x - rx) / meshResX;
    float py0 = (pos.y - ry) / meshResY;
    float px1 = (pos.x + rx) / meshResX;
    float py1 = (pos.y + ry) / meshResY;

    if (px0 <= mouseX && mouseX <= px1
     && py0 <= mouseY && mouseY <= py1) {
        ret = new Card(
            name, value::CardState::PSEUDO, { elem, 1 },
            { 0, 0, value::Action::GATHER, value::Element::NONE }, scene
        );
        // printf("%s\n", name.c_str());
    }

    return ret;
}