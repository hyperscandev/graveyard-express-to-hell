#ifndef ENGINE_H
#define ENGINE_H

// include required libraries
#include "tv/tv.h"
#include "Entity.h"
#include "GameMap.h"

class EventHandler;

/**
 * Game Engine class
 *
 * handles user input, rendering the game map, player
 */
class Engine {
	public:
		//! class constructor with parameters for game map and player as well as an instance of the event handler class
		Engine(EventHandler& event_handler, GameMap game_map, Entity player);
		//! handles user input
		void handle_events();
		//! renders player and game map to the framebuffer
		void render() const;
		const GameMap& getGameMapInstance() const;
		//! processes VBlank code
		void onVBlank() const;
	private:
		//! stupid framebuffer for now
		unsigned short *fb;
		//! instance of event handler reference
		EventHandler &event_handler;
		//! instance of game map
		GameMap game_map;
		//! player entity
		Entity player;
};
#endif
