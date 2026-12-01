#include "draw.h"
#include <math.h>
#include <vector>

#include "shaderprogram.h"

static struct {
	GLint color;
	GLuint vertices;
	GLuint mvpMatrix;
} program1;

static struct {
	GLuint x;
	GLuint y;
	GLuint mvpMatrix;
} program2;


static GLfloat transformMatrix[16];
static double screenWidth, screenHeight;
ShaderProgram *squareShaderProgram = 0;

struct colorDataStruct{
	GLfloat r, g, b, a;
};

static const char gVertexShader[] =
    "attribute vec4 vPosition;\n"
    "uniform vec4 uColor;\n"
    "uniform	 mat4	 mvp_matrix;	 // model-view-projection matrix\n"
    "varying vec4 fColor;"
    "void main() {\n"
    "  gl_Position = mvp_matrix * vPosition;\n"
    "  fColor = uColor;\n"
    "}\n";

static const char gFragmentShader[] =
    "varying vec4 fColor;\n"
    "void main() {\n"
    "  gl_FragColor = fColor; \n"
    "}\n";

inline void identityMatrix(GLfloat *matrix){
	for (int i = 0; i < 16; ++i){
		matrix[i] = 0;
	}
	for (int i = 0; i < 4; ++i){
		matrix[i + i*4] = 1;
	}
}

void modelTransform(unsigned int pointer, vec p, double a, double scaleX, double scaleY){
	identityMatrix(transformMatrix);

	auto s = sin(a), c = cos(a);

	transformMatrix[0] = c * scaleX / screenWidth * 2;
	transformMatrix[1] = s * scaleX / screenWidth * 2;
	transformMatrix[4] = -s * scaleY / screenHeight * 2;
	transformMatrix[5] = c * scaleY / screenHeight * 2;

	transformMatrix[12] = p.x / screenWidth * 2 - 1.;
	transformMatrix[13] = p.y / screenHeight * 2 - 1.;
	transformMatrix[14] = p.z;

    glUniformMatrix4fv(pointer, 1, GL_FALSE, transformMatrix);
}

void resetTransform(unsigned int pointer){
	identityMatrix(transformMatrix);
    glUniformMatrix4fv(pointer, 1, GL_FALSE, transformMatrix);
}

//Square
static const GLfloat gSquareVertices[] = { 0.f, 0.f, 1.f, 0.f, 1.f, 1.f, 0.f, 1.f };
static const GLfloat gSquareColors[] = {
		.8, .8, 1., 1,
};

void drawSquare(vec p, double a, double sx, double sy, DrawStyle drawStyle){
	squareShaderProgram->useProgram();

	modelTransform(program1.mvpMatrix, p, a / 180., sx, sy);
    glVertexAttribPointer(program1.vertices, 2, GL_FLOAT, GL_FALSE, 0, gSquareVertices);
    glEnableVertexAttribArray(program1.vertices);

    glUniform4fv(program1.color, 1, gSquareColors);

    glDrawArrays((drawStyle == DRAW_STYLE_LINES)? GL_LINE_LOOP: GL_TRIANGLE_FAN, 0, 4);

    glDisableVertexAttribArray(program1.vertices);
}

void setDimensions(double width, double height){
	screenWidth = width;
	screenHeight = height;
}

bool initDrawModule(double width, double height) {
	if (squareShaderProgram){
		delete squareShaderProgram;
	}
    squareShaderProgram = new ShaderProgram(gVertexShader, gFragmentShader);

    if (!squareShaderProgram->getProgram()) {
        debug_print("Could not create program.");
        return false;
    }

    squareShaderProgram->useProgram();
    checkGlError("glUseProgram");

	program1.vertices = squareShaderProgram->getAttribute("vPosition");
	program1.color = squareShaderProgram->getUniform("uColor");
	program1.mvpMatrix = squareShaderProgram->getUniform("mvp_matrix");


	setDimensions(width, height);
	return false;
}

void QuitDrawModule() {
	delete squareShaderProgram;
}

static const char gShapeVertexShader[] =
    "attribute vec2 vPosition;\n"
    "attribute vec2 vTexCoord;\n"
    "uniform mat4 mvp_matrix;\n"
    "varying vec2 fTexCoord;\n"
    "void main() {\n"
    "  gl_Position = mvp_matrix * vec4(vPosition, 0., 1.);\n"
    "  fTexCoord = vTexCoord;\n"
    "}\n";

static const char gShapeFragmentShader[] =
    "#ifdef GL_ES\n"
    "precision mediump float;\n"
    "#endif\n"
    "uniform vec4 uColor;\n"
    "uniform sampler2D uTexture;\n"
    "uniform float uUseTexture;\n"
    "varying vec2 fTexCoord;\n"
    "void main() {\n"
    "  vec4 texel = texture2D(uTexture, fTexCoord);\n"
    "  gl_FragColor = uColor * mix(vec4(1.), texel, uUseTexture);\n"
    "}\n";

static ShaderProgram *shapeShaderProgram = 0;
static struct {
	GLint vertices;
	GLint texCoords;
	GLint mvpMatrix;
	GLint color;
	GLint texture;
	GLint useTexture;
	GLuint vertexBuffer;
	GLuint texCoordBuffer;
} program3;

void drawShape(unsigned int mode, const float *vertices, int count,
		double x, double y, double angle, double scaleX, double scaleY,
		double r, double g, double b, double a,
		unsigned int texture, const float *texCoords) {
	if (!shapeShaderProgram) {
		shapeShaderProgram = new ShaderProgram(gShapeVertexShader, gShapeFragmentShader);
		program3.vertices = shapeShaderProgram->getAttribute("vPosition");
		program3.texCoords = shapeShaderProgram->getAttribute("vTexCoord");
		program3.mvpMatrix = shapeShaderProgram->getUniform("mvp_matrix");
		program3.color = shapeShaderProgram->getUniform("uColor");
		program3.texture = shapeShaderProgram->getUniform("uTexture");
		program3.useTexture = shapeShaderProgram->getUniform("uUseTexture");
		glGenBuffers(1, &program3.vertexBuffer);
		glGenBuffers(1, &program3.texCoordBuffer);
	}
	shapeShaderProgram->useProgram();

	// translate * scale * rotate, column major, the projection is identity
	identityMatrix(transformMatrix);
	auto s = sin(angle), c = cos(angle);
	transformMatrix[0] = c * scaleX;
	transformMatrix[1] = s * scaleY;
	transformMatrix[4] = -s * scaleX;
	transformMatrix[5] = c * scaleY;
	transformMatrix[12] = x;
	transformMatrix[13] = y;
	glUniformMatrix4fv(program3.mvpMatrix, 1, GL_FALSE, transformMatrix);

	glUniform4f(program3.color, r, g, b, a);
	glUniform1f(program3.useTexture, (texture && texCoords) ? 1.f : 0.f);
	glUniform1i(program3.texture, 0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);

	glBindBuffer(GL_ARRAY_BUFFER, program3.vertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 2 * count, vertices, GL_STREAM_DRAW);
	glVertexAttribPointer(program3.vertices, 2, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(program3.vertices);

	if (program3.texCoords != -1) {
		if (texture && texCoords) {
			glBindBuffer(GL_ARRAY_BUFFER, program3.texCoordBuffer);
			glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 2 * count, texCoords, GL_STREAM_DRAW);
			glVertexAttribPointer(program3.texCoords, 2, GL_FLOAT, GL_FALSE, 0, 0);
			glEnableVertexAttribArray(program3.texCoords);
		}
		else {
			glDisableVertexAttribArray(program3.texCoords);
			glVertexAttrib2f(program3.texCoords, 0, 0);
		}
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDrawArrays(mode, 0, count);

	glDisableVertexAttribArray(program3.vertices);
	if (program3.texCoords != -1) {
		glDisableVertexAttribArray(program3.texCoords);
	}
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindTexture(GL_TEXTURE_2D, 0);
}
