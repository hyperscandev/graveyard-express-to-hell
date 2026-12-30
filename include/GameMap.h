#ifndef GAMEMAP_H
#define GAMEMAP_H

#include "tv/tv.h"
#include "Tile_Types.h"
#include <vector>
#include <set>
#include"bresenham.h"
#include "Entity.h"

/**
 * Game Map class
 *
 * handles rendering the game map, players, enemies and objects
 */
class GameMap {
	public:
		//! class constructor
		GameMap();
		//! class constructor with parameters to define it's width and height and hold a set of entities
		GameMap(const unsigned int width, const unsigned int height, std::set<Entity> entities);
		//! returns the maps width
		unsigned int getWidth() const;
		//! returns the maps height
		unsigned int getHeight() const;
		//! sets a tile at a given x/y coordinate
		void set_tile(const unsigned short int x, const unsigned short int y, const Tile& tile);
		//! returns if the given coordinate is inbounds
		bool in_bounds(const unsigned short int x, const unsigned short int y) const;
		//! returns if the tile at the given x/y coordinate is walkable
		bool is_walkable(const unsigned short int x, const unsigned short int y) const;
		//! returns if the tile at the given x/y coordinate is transparent
		bool is_transparent(const unsigned short int x, const unsigned short int y) const;
		//! returns if the tile at the given x/y coordinate is visible
		bool is_visible(const unsigned short int x, const unsigned short int y) const;
		//! computes a field of view
		void compute_fov(const int px, const int py, const int radius);
		//! renders the game map
		void render(unsigned short *fb) const;
	private:
		//! the maps width
		unsigned int width;
		//! the maps height
		unsigned int height;
		//! vector of map tiles
		std::vector<std::vector<Tile> > tiles;
		//! set of entities
		std::set<Entity> entities;
		//! vector of tiles the player can currently see
		std::vector<std::vector<bool> > visible;
		//! vector of tile Tiles the player has seen before
		std::vector<std::vector<bool> > explored;
};
#endif
