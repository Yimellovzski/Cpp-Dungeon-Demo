#include "../include/game.hpp"
#include "../include/entities.hpp"
#include <string>
#include <algorithm>
#include <random>

int main() {
    CYAGame game;

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> goldDist(15, 100);
    std::uniform_int_distribution<> thknifeDist(3, 7);
    std::uniform_int_distribution<> potionDist(2, 4);

    
    // =========================================================================
    // TITLE SECTION
    // =========================================================================

    Room title;
    title.id = "title";
    title.isMenu = true;
    title.description = 
        "				========================================\n"
        "				=            Dungeon Crawler           =\n"
        "				========================================\n"
        "						-- Demo --		   ";
        
    title.choices['1'] = {"(1) New Game", [&game]() {
	game.player.hp = 50;
        game.player.items.clear();
        game.player.accessories.clear();
        game.loadRoom("armory"); 
    }};
    
    title.choices['2'] = {"(2) Continue", [&game]() {
        game.loadGame("savegame.txt");
    }};
    
    title.choices['3'] = {"(3) Quit", [&game]() {
        game.quit();
    }};

    // =========================================================================
    // ASSIGN ENEMIES
    // =========================================================================

    Enemy warrior = {"Undead Warrior", 30, 30};
    Enemy gun = {"Possessed Gun", 60, 60};

    // =========================================================================
    // ROOMS
    // =========================================================================

    Room armory;
    armory.id = "armory";
    armory.mapX = 0; armory.mapY = 0; armory.floor = 0; // The starting coordinate
    armory.description = "You wake up locked in an abandoned armory.";

    armory.choices['1'] = {"(1) Search Crates", [&game]() {
        if ((!game.player.hasItem("Rusty Key")) && (!game.player.hasAccessory("Dagger"))) {
            game.player.addItem("Rusty Key", 1);
	    game.player.addAccessory("Dagger");
            game.showMessage("You rummaged through the many crates and found a Rusty Key and a sharp Dagger.");
        } else {
            game.showMessage("Just some old straw. You already found the key.");
        }
    }};
    
    armory.choices['2'] = {"(2) Kick Door", [&game]() {
        game.player.hp -= 5;
        game.showMessage("You took damage after trying to kick open the iron door.");
    }};

    armory.choices['3'] = {"(3) Open Door", [&game, &warrior]() {
        if (game.player.hasItem("Rusty Key")) {
            if (warrior.isAlive()) {
                game.loadRoom("battle_warrior"); 
            } else {
                game.loadRoom("hallway"); 
            }
        } else {
            game.showMessage("It's locked tight. You need a key.");
        }
    }};

    armory.choices['4'] = {"(4) Lockpick?", [&game]() {
	game.showMessage("You attempted to lockpick with a pair of twigs & straws... Nothing happened.");
    }};

    Room hallway;
    hallway.id = "hallway";
    hallway.mapX = 8; hallway.mapY = 0; hallway.floor = 0; // 8 units East
    hallway.description = "You step into a dimly lit hallway.";

    hallway.choices['1'] = {"(1) Search Corpse", [&game]() {
	if (!game.player.hasAccessory("Map")) {
	   game.player.addAccessory("Map");
	   game.showMessage("You scour through the corpse and found a worn but useful Map!");
    	} else {
	   game.showMessage("The hallway appears to have left no valuable trinkets...");
	}
    }};

    hallway.choices['2'] = {"(2) Run Back", [&game]() {
	game.loadRoom("armory");
	game.showMessage("The dense armory door creaks open and you enter...");
    }};

    hallway.choices['3'] =  {"(3) Bedroom", [&game]() {
	game.loadRoom("bedroom");
    }};

    hallway.choices['4'] = {"(4) Explore", [&game]() {
	game.loadRoom("hall_joint");
	game.showMessage("You walked past the bedroom, reaching a wall splitting the corridor into 2 ways...");
    }};

    Room bedroom;
    bedroom.id = "bedroom";
    bedroom.mapX = 16; bedroom.mapY = 4; bedroom.floor = 0;
    bedroom.description = "You escaped into a strange-looking bedroom, everything looks new & untouched. A soft fragrance in the air invaded your nostrils upon entering...";
    
   bedroom.choices['1'] = {"(1) Save Game", [&game]() {
        game.saveGame("savegame.txt");
    }};
    
    bedroom.choices['2'] = {"(2) Take Nap", [&game]() {
        game.player.hp = game.player.maxHp;
        game.showMessage("You feel completely restored.");
    }};

    bedroom.choices['3'] = {"(3) Sleep (Save & Exit)", [&game]() {
	game.loadRoom("title");
    }};
    bedroom.choices['4'] = {"(4) Leave", [&game]() {
	game.loadRoom("hallway");
	game.showMessage("You left back to the hallway. The sweet fragrance slowly disipating...");
    }};

    Room joint;
    joint.id = "hall_joint";
    joint.mapX = 24; joint.mapY = 0; joint.floor = 0;
    joint.description = "You stood still in the intersection, undecided for your next move.";

    joint.choices['1'] = { "(1) Library", [&game]() {
	game.loadRoom("library");
	game.showMessage("You noticed the left of the hallway ends at a brightly lit library. You cannot help but wander in there.");
    }};
    
    joint.choices['2'] = { "(2) Down stairs", [&game]() {
	game.loadRoom("basement");
	game.showMessage("You notice the right of the hallway sloped down into a flight of stairs encircled by a thick dark fog, you ventured in. The dead cold moonlight shining down at it makes it even more terrifying.");
    }};
    
    joint.choices['3'] = { "(3) Go Back", [&game]() {
	game.loadRoom("hallway");
	game.showMessage("The indecisions plagued your mind and decided to go back after much hesitation...");
    }};
    
    Room basement;
    basement.id = "basement";
    basement.description = "You found a basement, its pitch black darkness apprehends your eyes. You use a basic spell to summon a Ward of Light to provide some illumination.";
    basement.mapX = 24; basement.mapY = 0; basement.floor = 1;

    basement.choices['1'] = {"(1) Explore", [&game]() {
	game.showMessage("You explored throughout the extensive basement and enter a strange dwelling...");
	game.loadRoom("secret_room");
    }};

    basement.choices['2'] = {"(2) Talk to Goblin?", [&game]() {
	game.loadRoom("talk_goblin_root");
    }};

    basement.choices['3'] = {"(3) Search Chest", [&game,&gen, &goldDist]() {
	Room& current = game.getRoom("basement");

	if (!current.isLooted) {
	   if (game.player.hasAccessory("Messenger's Bag")) {
		int goldFound  = goldDist(gen);
		game.player.addItem("Gold Coins", goldFound);
		current.isLooted = true;
		game.showMessage("You found an ancient warrior's chest and opened it to find " + std::to_string(goldFound) + " gold coins!");
	   }
	   else {
		game.showMessage("You can only carry a few items without a Messenger's Bag.");
	   }
	} else {
	   game.showMessage("The ancient warrior's chest was already looted.");
	}
    }};

    basement.choices['4'] = {"(4) Go Back", [&game]() {
	game.showMessage("The creeping penumbra plagues your mind with fear, prompting you to go back.");
	game.loadRoom("hall_joint");
    }};

    Room secret_room;
    secret_room.id = "secret_room";
    secret_room.description = "You ender a gilded-looking room, The air becomes heavy around you.";
    secret_room.mapX = 32; secret_room.mapY = 0; secret_room.floor = 1;

    secret_room.choices['1'] = {"(1) Open Trove", [&game]() {
	if ((game.player.items["Dark Amulet"] < 2) && (game.player.items["Tome of Knowledge"] < 4) && (game.player.items["Amber Stones"] < 1) && (game.player.items["Infused Tear drops"] < 3)) {
	   game.player.addItem("Dark Amulet", 2);
	   game.player.addItem("Tome of Knowledge", 4);
	   game.player.addItem("Amber Stones", 1);
	   game.player.addItem("Infused Tear drops", 3);
	   game.showMessage("There seemed to be unique relics, you snatch them all into your Messenger's Bag");
	} else {
	   game.showMessage("The trove appeared to have been already looted.");
	}
    }};
    
    secret_room.choices['2'] = {"(2) Inspect Pistol", [&game, &gun]() {
	if (gun.isAlive()) {
	   game.loadRoom("battle_gun");
	   game.showMessage("You inspected & handled the odd looking artifact, and before you knew it, it floats and turns at you on its own with its barrel facing you.");
	} else {
	   game.player.addAccessory("Possessed Gun");
	   game.showMessage("You returned to the secret room and get ahold of the gun triumphantly after your decisive battle.");
	}
    }};

    secret_room.choices['3'] = {"(3) Leave", [&game]() {
	game.loadRoom("basement");
	game.showMessage("You waste not a single minute more in that odd room and return to the basement.");
    }};

    Room library;
    library.id = "library";
    library.mapX = 24; library.mapY = -4; library.floor = 0;
    library.description = "The Library opens to your eyes as you reached the end of the hallway. It must be several stories high; You wonder who built this place...";

    library.choices['1'] = {"(1) Explore", [&game, &gen, &goldDist, &potionDist, &thknifeDist]() {
	Room& current = game.getRoom("library");

	if (!current.isLooted) {
	   if (!game.player.hasAccessory("Messenger's Bag")) {
		int potionFound = potionDist(gen);
		int goldFound = goldDist(gen);
		int thknifeFound = thknifeDist(gen);
		game.player.addAccessory("Messenger's Bag");
		game.player.addItem("Healing Balm", potionFound);
		game.player.addItem("Gold Coins", goldFound);
		game.player.addItem("Throwing Knives", thknifeFound);

		current.isLooted = true;

		game.showMessage("You found a Messenger's Bag alongside several other collectibles! (check inventory)");
	   }
	}
	else {
	  game.showMessage("You already found everything of value here.");
	}
    }};
    
    library.choices['2'] = {"(2) Speak to Ghost?", [&game]() {
	game.loadRoom("talk_ghost_root");
    }};
    
    library.choices['3'] = {"(3) Inspect Open Book", [&game]() {
	if (!game.player.hasAccessory("Ice Spell Book")) {
	   game.player.addAccessory("Ice Spell Book");
	   game.showMessage("You read through an open book left on one of the many tables. It turned out to be a book of spells, this could be useful...");
	} else {
	   game.showMessage("The reading tables are empty of knowledge now.");
	}
    }};
    
    library.choices['4'] = {"(4) Go Back", [&game]() {
	game.loadRoom("hall_joint");
	game.showMessage("The massive library overwhelmed your eyes, you retreat to the dark echoey corridors...");
    }};

    // =========================================================================
    // BATTLE ROOMS
    // =========================================================================
    
    Room battle_warrior;
    battle_warrior.id = "battle_warrior";
    battle_warrior.description = "A furious Undead Warrior reanimates from its slumber! You hear faint voices calling you.";
    battle_warrior.mapX = 0; battle_warrior.mapY = 0; battle_warrior.floor = 0;
    
    battle_warrior.choices['1'] = {"(1) Slash (Dagger)", [&game, &warrior]() {
        if (game.player.hasAccessory("Dagger")) {
            warrior.hp -= 15;
            
            if (!warrior.isAlive()) {
                game.loadRoom("hallway"); // Victory: transition to the actual room
                game.showMessage("You pierce the Undead Warrior's core! The path is clear.");
            } else {
                game.player.hp -= 5;
                // You can use showMessage as a real-time Combat Log
                game.showMessage("You slashed it! Undead Warrior's HP: " + std::to_string(warrior.hp) + ". It slashed you!");
            }
        } else {
            game.player.hp -= 10;
            game.showMessage("You punch it for 1 damage. It stabs you for 10! You need a weapon.");
        }
    }};

    battle_warrior.choices['2'] = {"(2) Heal (Balm)", [&game]() {
        if (game.player.items["Healing Balm"] > 0) {
            game.player.items["Healing Balm"]--;
            game.player.hp = std::min(game.player.hp + 50, game.player.maxHp);
            
            // The enemy gets a free hit while you heal!
            game.player.hp -= 5; 
            game.showMessage("You applied balm, but the Undead Warrior hit you in the middle of healing.");
        } else {
            game.showMessage("You reach for a balm, but your pouch is empty!");
        }
    }};

    battle_warrior.choices['3'] = {"(3) Flee", [&game]() {
        game.showMessage("You run away in terror, slamming the door behind you!");
        game.loadRoom("armory");
    }};

    Room battle_gun;
    battle_gun.id = "battle_gun";
    battle_gun.description = "The Possessed Gun appears to have been corrupted by a decaying soul that could not find rest...";
    battle_gun.mapX = 32; battle_gun.mapY = 0; battle_gun.floor = 1;

    battle_gun.choices['1'] = {"(1) Pierce (Knives)", [&game, &gun]() {
	if (game.player.hasItem("Throwing Knives")) {
	   gun.hp -= 15;
	   if (!gun.isAlive()) {
	       game.loadRoom("game_over");
	       game.showMessage("You landed the final blow on the Possessed Gun, freeing the wandering soul as the gun hits the ground.");
	   } else {
	       game.player.hp -= 15;
	       game.showMessage("You landed a Direct Hit! Possessed Gun's HP: " + std::to_string(gun.hp) + ". Its magic bullets landed at you!");
	   }
	} else {
	    game.player.hp -= 20;
	    game.showMessage("You try and dodge it, but the bullets catch up to you.");
	}
    }};
    
    battle_gun.choices['2'] = {"(2) Heal (Balm)", [&game]() {
        if (game.player.items["Healing Balm"] > 0) {
            game.player.items["Healing Balm"]--;
            game.player.hp = std::min(game.player.hp + 50, game.player.maxHp);
            
            game.player.hp -= 10; 
            game.showMessage("You applied balm, but the Possessed Gun shot you in the middle of healing.");
        } else {
            game.showMessage("You reach for a balm, but your pouch is empty!");
        }
    }};
    
    battle_gun.choices['3'] = {"(3) Flee", [&game]() {
	game.player.hp -= 15;
	game.showMessage("You try to escape the Gun, but it's too fast.");
    }};

    // =========================================================================
    // NPC DIALOGUE
    // ========================================================================= 

    Room talk_ghost_root;
    talk_ghost_root.id = "talk_ghost_root";
    talk_ghost_root.description = "Ghost: 'I have guarded this library for centuries. What seek you, mortal?'";
    talk_ghost_root.mapX = 24; talk_ghost_root.mapY = -4; talk_ghost_root.floor = 0;
    
    talk_ghost_root.choices['1'] = {"(1) 'Knowledge.'", [&game]() {
        game.loadRoom("talk_ghost_knowledge");
    }};
    
    talk_ghost_root.choices['2'] = {"(2) 'Treasure.'", [&game]() {
        game.player.hp -= 10;
        game.loadRoom("library");
        game.showMessage("Ghost: 'Greed is punished here!' The spirit drains your life force.");
    }};
    
    talk_ghost_root.choices['3'] = {"(3) [Leave]", [&game]() {
        game.loadRoom("library");
    }};

    Room talk_ghost_knowledge;
    talk_ghost_knowledge.id = "talk_ghost_knowledge";
    talk_ghost_knowledge.description = "Ghost: 'Then read the ancient tomes, but do not touch the sealed vault.'";
    talk_ghost_knowledge.mapX = 24; talk_ghost_knowledge.mapY = -4; talk_ghost_knowledge.floor = 0;
    
    talk_ghost_knowledge.choices['1'] = {"(1) 'Tell me of the vault.'", [&game]() {
	game.loadRoom("talk_ghost_vault");
    }};
    talk_ghost_knowledge.choices['2'] = {"(2) [Leave]", [&game]() {
        game.loadRoom("library");
    }};

    Room talk_ghost_vault;
    talk_ghost_vault.id = "talk_ghost_vault";
    talk_ghost_vault.description = "Ghost: 'It holds the possessed gun. It brings only... Death'";
    talk_ghost_vault.mapX = 24; talk_ghost_vault.mapY = -4; talk_ghost_vault.floor = 0;

    talk_ghost_vault.choices['1'] =  {" (1) 'Death?'", [&game](){
	game.loadRoom("talk_ghost_dungeon");
    }};

    talk_ghost_vault.choices['2'] = {" (2) Leave", [&game]() {
	game.loadRoom("library");
    }};

    Room talk_ghost_dungeon;
    talk_ghost_dungeon.id = "talk_ghost_dungeon";
    talk_ghost_dungeon.description = "If that's what you seek mere mortal, then meet it at the dungeon. But beware... it will find you when you least expect it.";
    talk_ghost_dungeon.mapX = 24; talk_ghost_dungeon.mapY = -4; talk_ghost_dungeon.floor = 0;

    talk_ghost_dungeon.choices['1'] = {"(1) 'Understood.'", [&game]() {
	game.loadRoom("library");
    }};
    
    talk_ghost_dungeon.choices['2'] = {"(2) 'You're weird.' (Leave)", [&game]() {
	game.loadRoom("library");
	game.showMessage("Ghost: 'Eccentricity is small price to pay for wisdom I would dare say, mortal...");

    }};

    Room talk_goblin_root;
    talk_goblin_root.id = "talk_goblin_root";
    talk_goblin_root.description = "Goblin: 'Greetings strange traveller, it appears that I have been found in the midst of my research.";
    talk_goblin_root.mapX = 24; talk_goblin_root.mapY = 4; talk_goblin_root.floor = 1;

    talk_goblin_root.choices['1'] = {"(1) 'Research?'", [&game]() {
	game.loadRoom("talk_goblin_research");
    }};
    talk_goblin_root.choices['2'] = {"(2) 'Why are you here?'", [&game]() {
	game.loadRoom("talk_goblin_why");
    }};
    talk_goblin_root.choices['3'] = {"(3) Leave", [&game]() {
	game.loadRoom("basement");
	game.showMessage("The goblin glanced at you one more time before deciding to focus back on their experiments.");
    }};

    Room talk_goblin_why;
    talk_goblin_why.id = "talk_goblin_why";
    talk_goblin_why.description = "Goblin: 'Ah, well you see... Us goblins are not very fond of magic, we prefer the clockwork and rattling of the machine than to dabble in the arcane arts.'";
    talk_goblin_why.mapX = 24; talk_goblin_why.mapY = 4; talk_goblin_why.floor = 1;

    talk_goblin_why.choices['1'] = {"(1) 'Magic is easy.'", [&game]() {
	game.loadRoom("talk_goblin_magic");
    }};
    talk_goblin_why.choices['2'] = {"(2) 'Do you live here?'", [&game]() {
	game.loadRoom("talk_goblin_living");
    }};
    talk_goblin_why.choices['3'] = {"(3) Leave", [&game]() {
	game.loadRoom("basement");
    }};
    
    Room talk_goblin_magic;
    talk_goblin_magic.id = "talk_goblin_magic";
    talk_goblin_magic.description = "Goblin: 'I agree, but goblins are firm believers that the earth can provide its fair share of magic through technology.'";
    talk_goblin_magic.mapX = 24; talk_goblin_magic.mapY = 4; talk_goblin_magic.floor = 1;

    talk_goblin_magic.choices['1'] = {"(1) 'Got it.'", [&game]() {
	game.loadRoom("basement");
    }};
    talk_goblin_magic.choices['2'] = {"(2) 'Goblins are peculiar.'", [&game]() {
	game.loadRoom("basement");
    }};
    talk_goblin_magic.choices['3'] = {"(3) Leave", [&game]() {
	game.loadRoom("basement");
    }};
    
    Room talk_goblin_living;
    talk_goblin_living.id = "talk_goblin_living";
    talk_goblin_living.description = "Goblin: 'Indeed, these are my quarters, stranger. But I am not from here, I am on a mission and I was sent here to study this place.'";
    talk_goblin_living.mapX = 24; talk_goblin_living.mapY = 4; talk_goblin_living.floor = 1;

    talk_goblin_living.choices['1'] = {"(1) 'Where are we?'", [&game]() {
	game.loadRoom("talk_goblin_dungeon");
    }};
    talk_goblin_living.choices['2'] = {"(2) 'Mission?", [&game]() {
	game.loadRoom("talk_goblin_mission");
    }};
    talk_goblin_living.choices['3'] = {"(3) Leave", [&game]() {
	game.loadRoom("basement");
    }};
    
    Room talk_goblin_dungeon;
    talk_goblin_dungeon.id = "talk_goblin_dungeon";
    talk_goblin_dungeon.description = "Goblin: 'Well, from the information me and my team has gathered, this is an ancient mansion that once was used by a tyrannical ruler turned Wraith.'";
    talk_goblin_dungeon.mapX = 24; talk_goblin_dungeon.mapY = 4; talk_goblin_dungeon.floor = 1;

    talk_goblin_dungeon.choices['1'] = {"(1) 'I see.'", [&game]() {
	game.loadRoom("basement");
	game.showMessage("You keep that information in mind before forgetting it right after leaving the goblin.");
    }};
    
    Room talk_goblin_mission;
    talk_goblin_mission.id = "talk_goblin_mission";
    talk_goblin_mission.description = "Goblin: 'It's private, but the jist is that we are always researching what's the root cause of magic.'";
    talk_goblin_mission.mapX = 24; talk_goblin_mission.mapY = 4; talk_goblin_mission.floor = 1;

    talk_goblin_mission.choices['1'] = {"(1) 'I see.'", [&game]() {
	game.loadRoom("basement");
	game.showMessage("You keep that information in mind before forgetting it right after leaving the goblin.");
    }};

    Room talk_goblin_research;
    talk_goblin_research.id = "talk_goblin_research";
    talk_goblin_research.description = "Goblin: 'I am creating a device capable of predicting the future of all things, even insignificant critters like wisps and flies.'";
    talk_goblin_research.mapX = 24; talk_goblin_research.mapY = 4; talk_goblin_research.floor = 1;

    talk_goblin_research.choices['1'] = {"(1) 'That's it?'", [&game]() {
	game.loadRoom("talk_goblin_question");
    }};
    talk_goblin_research.choices['2'] = {"(2) 'How does it work?'", [&game]() {
	game.loadRoom("talk_goblin_how");
    }};
    talk_goblin_research.choices['3'] = {"(3) Leave", [&game]() {
	game.loadRoom("basement");
    }};
    
    Room talk_goblin_question;
    talk_goblin_question.id = "talk_goblin_question";
    talk_goblin_question.description = "Goblin: 'There is much more to it than what I just explained, strange traveller. I just need to look for the blueprints...'";
    talk_goblin_question.mapX = 24; talk_goblin_question.mapY = 4; talk_goblin_question.floor = 1;

    talk_goblin_question.choices['1'] = {"(1) 'Take your time.'", [&game]() {
	game.loadRoom("basement");
	game.showMessage("You ended up retiring from the conversation.");
    }};
    
    Room talk_goblin_how;
    talk_goblin_how.id = "talk_goblin_how";
    talk_goblin_how.description = "Goblin: 'Through the vitality of a being that gets syphoned through a needle which passes through an extensive network of wires, the machine reads and predicts likely outcomes.'";
    talk_goblin_how.mapX = 24; talk_goblin_how.mapY = 4; talk_goblin_how.floor = 1;

    talk_goblin_how.choices['1'] = {"(1) 'Interesting.'", [&game]() {
	game.loadRoom("basement");
	game.showMessage("Goblin: 'Wait! I haven't shown the internal parts yet!'");
    }};
    talk_goblin_how.choices['2'] = {"(2) Leave", [&game]() {
	game.loadRoom("basement");
	game.showMessage("The babbling of the keen goblin numbs your mind and you lose interest in the conversation.");
    }};
    
    // =========================================================================
    // GAME OVER SCREEN
    // =========================================================================

    Room gameOver;
    gameOver.id = "game_over";
    gameOver.isMenu = true;
    gameOver.description = "\n\n						[ THANK YOU FOR PLAYING THIS SHORT GAME PROJECT DEMO! ]";
    
    gameOver.choices['1'] = {"(1) Return to Menu", [&game]() {
        game.player.hp = game.player.maxHp;
        game.player.items.clear();
        game.player.accessories.clear();
        game.loadRoom("title");
    }};
    gameOver.choices['2'] = {"(2) Quit Game", [&game]() {
        game.quit();
    }};

    // =========================================================================
    // ROOM LOADER
    // =========================================================================

    game.addRoom(title);
    game.addRoom(gameOver);
    game.addRoom(armory);
    game.addRoom(hallway);
    game.addRoom(bedroom);
    game.addRoom(joint);
    game.addRoom(basement);
    game.addRoom(library);
    game.addRoom(battle_warrior);
    game.addRoom(battle_gun);
    game.addRoom(talk_ghost_root);
    game.addRoom(talk_ghost_knowledge);
    game.addRoom(talk_ghost_vault);
    game.addRoom(talk_ghost_dungeon);
    game.addRoom(talk_goblin_root);
    game.addRoom(talk_goblin_research);
    game.addRoom(talk_goblin_why);
    game.addRoom(talk_goblin_magic);
    game.addRoom(talk_goblin_living);
    game.addRoom(talk_goblin_dungeon);
    game.addRoom(talk_goblin_question);
    game.addRoom(talk_goblin_mission);
    game.addRoom(talk_goblin_how);
    game.addRoom(secret_room);

    game.loadRoom("title"); // <- Initialize game in...
    game.run();

    return 0;
}
