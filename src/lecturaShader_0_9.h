#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS  // Evita advertencias en Visual Studio
#endif

#include <glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

GLuint vertexShader, fragmentShader; // Definición de shaders
GLuint progShader;                   // Definición del shader program

// Función para leer archivos de texto
std::string textFileRead(const char *filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ: " << filePath << std::endl;
        return "";
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

// Función para imprimir errores de shader
void printShaderInfoLog(GLuint shader) {
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint logLength;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0) {
            std::vector<char> infoLog(logLength);
            glGetShaderInfoLog(shader, logLength, nullptr, infoLog.data());
            std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog.data() << std::endl;
        }
    }
}

// Función para imprimir errores de programa
void printProgramInfoLog(GLuint program) {
    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLint logLength;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0) {
            std::vector<char> infoLog(logLength);
            glGetProgramInfoLog(program, logLength, nullptr, infoLog.data());
            std::cerr << "ERROR::PROGRAM::LINKING_FAILED\n" << infoLog.data() << std::endl;
        }
    }
}

// Función para compilar shaders
GLuint compileShader(const char *source, GLenum type) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    printShaderInfoLog(shader);
    return shader;
}

// Función para crear y enlazar shaders al programa
GLuint setShaders(const char *vertexPath, const char *fragmentPath) {
    // Leer los archivos de los shaders
    std::string vertexCode = textFileRead(vertexPath);
    std::string fragmentCode = textFileRead(fragmentPath);
    
    if (vertexCode.empty() || fragmentCode.empty()) {
        return 0;  // Retornar 0 si hubo error al leer los shaders
    }

    // Compilar shaders
    vertexShader = compileShader(vertexCode.c_str(), GL_VERTEX_SHADER);
    fragmentShader = compileShader(fragmentCode.c_str(), GL_FRAGMENT_SHADER);

    // Crear programa de shaders
    progShader = glCreateProgram();
    glAttachShader(progShader, vertexShader);
    glAttachShader(progShader, fragmentShader);
    glLinkProgram(progShader);
    printProgramInfoLog(progShader);

    // Liberar shaders una vez enlazados
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return progShader;
}
