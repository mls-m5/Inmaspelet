/*
 * draw.h
 *
 *  Created on: 19 aug 2014
 *      Author: mattias
 */

#ifndef DRAW_H_
#define DRAW_H_



struct vec {
	vec(double x, double y, double z): x(x), y(y), z(z) {}
	vec(double x, double y): x(x), y(y), z(0) {}
	double x; double y; double z;
};

enum DrawStyle {
	DRAW_STYLE_FILLED,
	DRAW_STYLE_LINES
};

bool initDrawModule(double width, double height);
void QuitDrawModule();

void modelTransform(unsigned int pointer, vec p, double a, double scaleX, double scaleY);
void resetTransform(unsigned int poniter);
void setCam(vec p, double a);
void drawSquare(vec p, double a, double scaleX, double scaleY, DrawStyle);
void setDimensions(double width, double height);

// Draws vertices (x, y pairs) moved to (x, y), scaled by (scaleX, scaleY)
// and rotated by angle (radians), as glTranslate, glScale and glRotate did,
// with a shader, so that it also works with OpenGL ES 2 and WebGL. With a
// texture, texCoords has a (u, v) pair for each vertex.
void drawShape(unsigned int mode, const float *vertices, int count,
		double x, double y, double angle, double scaleX, double scaleY,
		double r, double g, double b, double a,
		unsigned int texture = 0, const float *texCoords = 0);

#endif /* DRAW_H_ */
