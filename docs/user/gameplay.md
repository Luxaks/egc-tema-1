- **[Docs home](../home.md)**

Read more on the [wiki](https://antifandom.com/genshin-impact/wiki/Genius_Invokation_TCG/Rules/).

## Game flow

The goal of the game is to play cards and deal damage to your opponent until all of their Heroes are defeated.

### Main menu

Upon booting the game, you can choose to play against the AI opponent or against another player.
When going against a human, the game takes the pass-and-play approach: the game will show the active player's side of the board.

Deck configuration was planned but didn't make it in the game, so in each match the players get random cards and Heroes.

### Starting a round

When the round starts, dice are rolled and play begins with Player 1.
Currently dice cannot be rerolled, but they can be changed using certain cards.

On future rounds, Support cards also take effect at this time, and each player draws 2 cards (up to 10 and until the deck is empty).

### Playing cards

In order to play cards, the active player needs to hover on the upper left side of the screen, where the dice tray will appear.

Select the dice necessary to play a card by clicking on them, then click and drag the card onto the board.
Attempting to play a card without having the required dice ready will cause the card to go back to your hand.

During your turn, you can play as many cards as you want, as long as you can pay for them.
Once you have no available actions, you can end the round early.

![Dice tray](../res/dice.png)

### Hero actions

After playing cards from your hand, you can take one of 4 actions to pass the turn to your opponent:

* Use the active Hero's basic attack (press Q or click the top button in the lower right; cost 2 x any) - deal DMG to your opponent
  * Mona will deal 1 Hydro DMG; every other Hero will deal 2 Physical DMG

* Use the active Hero's skill (press W or click the bottom button in the lower right; cost 3 x Hero's element) - produce a special effect, described below at ***Cards and elements/Heroes***

* Switch to another Hero (click on the Hero; cost 1 x Hero's element) - they will become your active Hero, which you can use on the next turn

* End round (press F or click on the button on the left side of the screen) - stop taking turns in the current round; this will allow your opponent to take as many turns as they want, provided they have available actions.

Switching can also happen automatically, when your current Hero falls or when certain reactions occur. However these will not cost an extra turn, unlike voluntary switching.

### Ending the match

Once all 3 of your opponent's Heroes are defeated, you win. If they manage to do this first, you lose.

You can then start a new match with the same settings (i.e. against human/AI) or go back to the main menu.

## Cards and elements

![Types of cards in hand](../res/hand.png)

### Card types

There are 4 different card types:

* **Event** cards have an immediate effect (depicted with a circle)
* **Support** cards take effect at the beginning of the next 2 turns (depicted with a pentagon)
* **Summons** take effect at the end of the next 3 turns
* **Equipment** cards take effect alongside the Hero's basic attack (depicted with a ring).

Unlike the other 3, Summons are special and cannot be played from the deck. Rather, they can appear from certain Heroes' skills, or from the Bloom reaction.

### Effects

Each card has a certain effect. Its power level is indicated in the lower left corner of the card.

* Deal DMG, Physical or elemental (depicted with the corresponding symbol)
* Heal the active Hero (depicted with a green cross)
* Grant a shield to the active Hero (depicted with a shield)
* Draw cards (depicted with 2 cards)
* Roll dice of a specific element or random (depicted with 2 dice).

![Card effect symbols](../res/cards.png)

### Elemental reactions

Dealing elemental DMG can have various effects if the target already has an element applied.

The following table shows all reactions, with the columns representing the applied element and the rows representing the currently dealt elemental DMG. Note that Anemo and Geo cannot be applied.

|             | **Electro**     | **Dendro** | **Hydro**       | **Pyro**   | **Cryo**     |
|-------------|-----------------|------------|-----------------|------------|--------------|
| **Anemo**   | Swirl           | -//-       | -//-            | -//-       | -//-         |
| **Geo**     | Crystallize     | -//-       | -//-            | -//-       | -//-         |
| **Electro** |                 | Quicken    | Electro-Charged | Overloaded | Superconduct |
| **Dendro**  | Quicken         |            | Bloom           | Burning    |              |
| **Hydro**   | Electro-Charged | Bloom      |                 | Vaporize   | Frozen       |
| **Pyro**    | Overloaded      | Burning    | Vaporize        |            | Melt         |
| **Cryo**    | Superconduct    |            | Frozen          | Melt       |              |

* **Swirl** will apply the element to the inactive Heroes

* **Crystallize** will grant the attacker 1 shield

* **Electro-Charged** and **Superconduct** will deal 1 DMG to the inactive Heroes

* **Quicken** and **Overloaded** will cause the opponent to switch to their next Hero (towards the right, wrapping around)

* **Burning**, **Vaporize**, and **Melt** will deal additional DMG to the defender

* **Bloom** will generate a *Dendro Core* on the attacker's side

* **Frozen** will cause the defender to become unactionable until the end of the round or until hit with certain elements. However, a frozen Hero will **not** be automatically switched, essentially costing the defender a turn in addition to the lost HP.

### Dice costs

Dice are also bound by the "laws" of the elements, therefore a card cannot be played using just any dice. Instead, the dice used must match the cost show in the upper left corner of the card.

When the dice symbol is coloured, simply choose that amount of matching dice. You can also replace them with the white Omni dice, which can represent any element.

When the dice symbol is white, you need dice of the same element, however that can be any element you want. Meaning that you can choose either Hydro or Pyro dice (or any other kind), but they all need to be of that same element.

When the dice symbol is grey, you can use any dice, no matter their element. As long as the number of dice is correct, the card can be played.

## Heroes

Each Hero has an associated element, which represents the cost for switching to that Hero, as well as using their skill.

When using their basic attack, all Heroes deal 2 Physical DMG (except Mona).
Some heroes can become *infused*, in which case they will deal DMG of their element instead. Infusion is shown as a border around the Hero.

### Venti

His element is Anemo.

His skill summons a *Stormzone*, which deals 2 Anemo DMG.

### Noelle

Her element is Geo.

Her skill grants 2 shield and infusion for 2 turns.

### Fischl

Her element is Electro.

Her skill summons *Oz*, who deals 1 Electro DMG.

### Collei

Her element is Dendro.

Her skill deals 3 Dendro DMG.

### Mona

Her element is Hydro.

Her skill creates a *Reflection*, which deals 2 Hydro DMG.

Unlike the other Heroes, she is always infused, but deals less DMG.
As such, her basic attack deals 1 Hydro DMG.

### Hu Tao

Her element is Pyro.

Her skill deals 1 Pyro DMG and grants infusion for 2 turns.

### Ganyu

Her element is Cryo.

Her skill creates an *Ice Lotus* which heals by 1 HP. She also gains infusion for 3 turns.

![The 7 Heroes](../res/heroes.png)
