/* Hello Triangle - código adaptado de https://learnopengl.com/#!Getting-started/Hello-Triangle
 *
 * Adaptado por Rossana Baptista Queiroz
 * para a disciplina de Processamento Gráfico - Unisinos
 * Versão inicial: 7/4/2017
 * Última atualização em 13/08/2024
 *
 */

#include <iostream>
#include <string>
#include <assert.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace glm;
using namespace std;

vec3 position = vec3(0.0f);
float scaleFactor = 1.0f;

void key_control(GLFWwindow *window, int key, int scancode, int action, int mode)
{
	if (action == GLFW_PRESS || action == GLFW_REPEAT)
	{
		// MOVIMENTO
		if (key == GLFW_KEY_I) position.z -= 0.1f;
		if (key == GLFW_KEY_J) position.z += 0.1f;
		if (key == GLFW_KEY_W) position.y += 0.1f;
		if (key == GLFW_KEY_A) position.x -= 0.1f;
		if (key == GLFW_KEY_S) position.y -= 0.1f;
		if (key == GLFW_KEY_D) position.x += 0.1f;
		if (key == GLFW_KEY_LEFT_BRACKET) scaleFactor -= 0.1f;
		if (key == GLFW_KEY_RIGHT_BRACKET) scaleFactor += 0.1f;
	}
}

const GLchar *vertexShaderSource = R"(
#version 400
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 color;
uniform mat4 model;
uniform mat4 projection;
out vec3 fragColor;
void main()
{
	gl_Position = projection * model * vec4(position, 1.0);
	fragColor = color;
})";

const GLchar *fragmentShaderSource = R"(
#version 400
in vec3 fragColor;
out vec4 color;
void main()
{
	color = vec4(fragColor, 1.0);
})";


GLuint setupShader()
{
	GLuint vs = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vs, 1, &vertexShaderSource, NULL);
	glCompileShader(vs);

	GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fs, 1, &fragmentShaderSource, NULL);
	glCompileShader(fs);

	GLuint program = glCreateProgram();
	glAttachShader(program, vs);
	glAttachShader(program, fs);
	glLinkProgram(program);

	glDeleteShader(vs);
	glDeleteShader(fs);

	return program;
}

GLuint setupGeometry()
{
	GLfloat vertices[] = {
		// Front
		-0.5,-0.5, 0.5, 1,0,0,
		 0.5,-0.5, 0.5, 1,0,0,
		 0.5, 0.5, 0.5, 1,0,0,
		-0.5,-0.5, 0.5, 1,0,0,
		 0.5, 0.5, 0.5, 1,0,0,
		-0.5, 0.5, 0.5, 1,0,0,

		// Back
		-0.5,-0.5,-0.5, 0,1,0,
		 0.5, 0.5,-0.5, 0,1,0,
		 0.5,-0.5,-0.5, 0,1,0,
		-0.5,-0.5,-0.5, 0,1,0,
		-0.5, 0.5,-0.5, 0,1,0,
		 0.5, 0.5,-0.5, 0,1,0,

		// Left
		-0.5,-0.5,-0.5, 0,0,1,
		-0.5,-0.5, 0.5, 0,0,1,
		-0.5, 0.5, 0.5, 0,0,1,
		-0.5,-0.5,-0.5, 0,0,1,
		-0.5, 0.5, 0.5, 0,0,1,
		-0.5, 0.5,-0.5, 0,0,1,

		// Right
		 0.5,-0.5,-0.5, 1,1,0,
		 0.5, 0.5, 0.5, 1,1,0,
		 0.5,-0.5, 0.5, 1,1,0,
		 0.5,-0.5,-0.5, 1,1,0,
		 0.5, 0.5,-0.5, 1,1,0,
		 0.5, 0.5, 0.5, 1,1,0,

		// Top
		-0.5, 0.5,-0.5, 1,0,1,
		-0.5, 0.5, 0.5, 1,0,1,
		 0.5, 0.5, 0.5, 1,0,1,
		-0.5, 0.5,-0.5, 1,0,1,
		 0.5, 0.5, 0.5, 1,0,1,
		 0.5, 0.5,-0.5, 1,0,1,

		// base
		-0.5,-0.5,-0.5, 0,1,1,
		 0.5,-0.5, 0.5, 0,1,1,
		-0.5,-0.5, 0.5, 0,1,1,
		-0.5,-0.5,-0.5, 0,1,1,
		 0.5,-0.5,-0.5, 0,1,1,
		 0.5,-0.5, 0.5, 0,1,1,
	};

	GLuint VBO, VAO;
	glGenBuffers(1, &VBO);
	glGenVertexArrays(1, &VAO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
	glEnableVertexAttribArray(1);

	return VAO;
}

int main()
{
	glfwInit();

	GLFWwindow *window = glfwCreateWindow(800, 600, "Cubo 3D - Guilherme Tarrasconi!", NULL, NULL);
	glfwMakeContextCurrent(window);

	glfwSetKeyCallback(window, key_control);
	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	glEnable(GL_DEPTH_TEST);

	GLuint shader = setupShader();
	GLuint VAO = setupGeometry();

	glUseProgram(shader);

	mat4 projection = perspective(radians(45.0f), 800.0f/600.0f, 0.1f, 100.0f);
	glUniformMatrix4fv(glGetUniformLocation(shader,"projection"),1,GL_FALSE,value_ptr(projection));

	while (!glfwWindowShouldClose(window))
	{
		glfwPollEvents();
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glBindVertexArray(VAO);

		mat4 model = mat4(1.0f);
		model = translate(model, vec3(0,0,-3));
		model = translate(model, position);
		model = scale(model, vec3(scaleFactor));

		glUniformMatrix4fv(glGetUniformLocation(shader,"model"),1,GL_FALSE,value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glfwSwapBuffers(window);
	}

	glfwTerminate();
	return 0;
}
