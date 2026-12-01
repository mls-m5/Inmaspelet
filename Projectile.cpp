/*
 * Projectile.cpp
 *
 *  Created on: 15 nov 2014
 *      Author: Mattias Larsson Sköld
 */

#include "Projectile.h"

#include <SDL2/SDL_opengl.h>
#include "draw.h"
#include "common.h"
namespace Space {

Projectile::Projectile(Game *game, double x, double y)
:_posX(x)
,_posY(y)
,_game(game)
{
}

Projectile::~Projectile() {
}

void Projectile::draw() {
	// A white triangle, drawn with a shader (draw.cpp) instead of glBegin.
	static const float vertices[] = {0, + 1,  - .5, - 1,  + .5, - 1};
	drawShape(GL_TRIANGLES, vertices, 3, _posX, _posY, _angle * pi / 180.,
			.01, .01, 1, 1, 1, 1);
}

void Projectile::update(double t) {
	_posY += _speed;
}

} /* namespace Space */
