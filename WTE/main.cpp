#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

using namespace std;
// ===============|| define variables ||===============
float display[2] = {1280,720};

const char* v_shader_S = R"(
#version 330 core
layout (location = 0) in vec3 aPos;



void main () {
	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0f);
}
)";

const char* f_shader_S = R"(
#version 330 core

out vec4 FragColor;
uniform vec4 ourColor;

void main (){

	FragColor = ourColor;
}
)";


// ===============|| prototypes ||===============
void frameBuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
int checkShader(unsigned int shader, std::string name);
int checkProgram(unsigned int program);

void APIENTRY glDebugOutput(
	GLenum source,
	GLenum type,
	unsigned int id,
	GLenum severity,
	GLsizei length,
	const char* message,
	const void* userParam);


int main() {
	// ===============|| glfw initialize ||===============
	cout << "initializing glfw...\n";
	if (!glfwInit()) {
		cerr << "failed to initialize glfw\n";
		return -1;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	
	// ===============|| window init ||===============

	cout << "initializing Window...\n";
	GLFWwindow* window = glfwCreateWindow(display[0], display[1], "WT learn OPGL V0.2", NULL, NULL);
	if (window == NULL) {
		cout << "Failed to create window\n";
		glfwTerminate();
		return - 1;
	}
	glfwMakeContextCurrent(window);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
		cout << "Failed to initialize GLAD\n";
		return -1;
	}
	glfwSetFramebufferSizeCallback(window, frameBuffer_size_callback);
	
	float vertices[] = {
	 0.5f,  0.5f, 0.0f,  // top right
	 0.5f, -0.5f, 0.0f,  // bottom right
	-0.5f, -0.5f, 0.0f,  // bottom left
	-0.5f,  0.5f, 0.0f   // top left 
	};
	unsigned int indices[] = {  // note that we start from 0!
		0, 1, 3,   // first triangle
		1, 2, 3    // second triangle
	};
	
	// ===============|| VAO & VBO ||===============
	cout << "initializing VAO & VBO...\n";
	unsigned int VAO,VBO,EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
	
	// ===============|| shader compile ||===============

	cout << "compiling Shaders...\n";
	unsigned int shaderProgram, vertexShader, fragmentShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	shaderProgram = glCreateProgram();

	glShaderSource(vertexShader, 1, &v_shader_S, NULL);
	glCompileShader(vertexShader);
	glShaderSource(fragmentShader, 1, &f_shader_S, NULL);
	glCompileShader(fragmentShader);

	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	if (!checkShader(vertexShader, "Vertex Shader Compilation is Failed ->>>\n"))return  -1;
	if (!checkShader(fragmentShader, "Fragment Shader Compilation is Failed ->>>\n"))return  -1;
	if (!checkProgram(shaderProgram))return  -1;

	glUseProgram(shaderProgram);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	glVertexAttribPointer(0,3,GL_FLOAT,GL_FACTOR_ALPHA_MODULATE_IMG,3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);


	// ===============| Uniforms |===============

	int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");
	// ===============| debug system |===============
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);

	glEnable(GL_DEBUG_OUTPUT);
	glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);

	glDebugMessageCallback(glDebugOutput, nullptr);
	// ===============| Main Loop |===============
	cout << "M_Loop is Starting...\n";
	while (!glfwWindowShouldClose(window)) {

		processInput(window);
		glClearColor(0.1f,0.3f,0.45f,1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);
		float timeValue = glfwGetTime();
		float greenValue = sin(timeValue) / 2.0f + 0.5f;
		glUniform4f(vertexColorLocation, 0.0f, greenValue, 0.0f, 1.0f);
		//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);

		glfwSwapBuffers(window);
		glfwPollEvents();

	}

	glfwTerminate();
	return 0;
}



// ====================================================| Functions |====================================================
int checkShader(unsigned int shader, std::string name) {
	int success;
	char infoLog[512];

	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if (!success) {
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		cerr << "Shader Compile Error ("<< name << "):\n"
			 << infoLog << std::endl;
		return 0;
	}
	return 1;
}
int checkProgram(unsigned int program) {
	int success;
	char infoLog[512];

	glGetProgramiv(program, GL_LINK_STATUS, &success);

	if (!success) {
		glGetProgramInfoLog(program, 512, NULL, infoLog);
		std::cerr << "Program Link Error:\n"
			<< infoLog << std::endl;
		return 0;
	}
	return 1;
}

void frameBuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}
void processInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, GL_TRUE);
	};
}
void APIENTRY glDebugOutput(GLenum source,GLenum type,unsigned int id,GLenum severity,GLsizei length,const char* message,const void* userParam){
	std::cout << "OpenGL Debug message: " << message << std::endl;
}

