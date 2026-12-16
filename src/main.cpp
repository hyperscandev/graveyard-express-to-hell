/*

This is part of the Mattel HyperScan SDK by ppcasm (ppcasm@gmail.com)

This example was coded by hyperscandev (https://hyperscandev.glitch.me)

This is the basic Hello World! example. It contains the very barebones code necessary to show "Hello World!" on the screen.

*/

#include "tv/tv.h"
#include "../include/Palette.h"
#include "../include/ProceduralGenerator.h"
#include "../include/Entity.h"
#include "../include/InputHandlers.h"
#include "../include/Engine.h"
#include "../include/InterruptsManager.h"
#include <set>

// constants
const unsigned short int SCREEN_WIDTH = 79;
const unsigned short int SCREEN_HEIGHT = 29;
const unsigned short int MAP_WIDTH = 79;
const unsigned short int MAP_HEIGHT = 24;
const unsigned short int ROOM_MAX_SIZE = 5;
const unsigned short int ROOM_MIN_SIZE = 3;
const unsigned short int MAX_ROOMS = 10;
const unsigned short int MAX_MONSTERS_PER_ROOM = 2;

int main(){
	
	int nExitCode = 0;
	/************************************************************************/
	/*   TODO: add your code here                                           */
	/************************************************************************/

	/*
	 Set TV output up with RGB565 color scheme and make set all framebuffers
	 to stupid framebuffer address, TV_Init will select the first framebuffer
	 as default.
	*/
	tv_init(RESOLUTION_640_480, COLOR_RGB565, 0xA0400000, 0xA0400000, 0xA0400000);

	// initialize the palette
	init_palette();

	// create instance of event handler
	EventHandler events = EventHandler();

	/*create the player entity */
	Entity player = Entity(SCREEN_WIDTH / 2, (SCREEN_HEIGHT / 2) - 5, "@", 0);

	/* create a dungeon */
	GameMap game_map = generate_dungeon(MAX_ROOMS, ROOM_MIN_SIZE, ROOM_MAX_SIZE, MAP_WIDTH, MAP_HEIGHT, MAX_MONSTERS_PER_ROOM, player);

	// create instance of the game engine
	Engine engine = Engine(events, game_map, player);

	// create instance of the interrupt manager
	InterruptsManager& interrupts_manager = InterruptsManager::getInstance();

	while(1){
		// check if a VBlank iterrupt has occured
		if(interrupts_manager.isFrameReady()) {
			// run the vblank handler code in the engine class
			engine.onVBlank();
			// acknowledge and clear the flag
			interrupts_manager.clearFrameReady();
		}
		
		// render the screen
		engine.render();

		// get events
		engine.handle_events();
	}
		
	return nExitCode;
}
