#pragma once
// Shader.h
// FROM: Model Loading lab shader.h (whole class, same code; Lab 5 shader.h is the same idea)
// Reads a .vert and a .frag file, compiles + links them, and has setters to send uniforms.
// learnopengl.com/Getting-started/Shaders ("Our own shader class")

#include <glad/glad.h>           // OpenGL functions
#include <glm/glm.hpp>           // vec3, mat4

#include <string>
#include <fstream>               // ifstream: read a file
#include <sstream>               // stringstream: turn the file into one string
#include <iostream>              // print errors

class Shader
{
public:
    unsigned int ID;             // the OpenGL program id

    Shader(const char* vertexPath, const char* fragmentPath)
    {
        // 1. read both shader files into strings
        std::string vertexCode;
        std::string fragmentCode;
        std::ifstream vShaderFile;
        std::ifstream fShaderFile;
        vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);   // make a missing file throw an error
        fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try
        {
            vShaderFile.open(vertexPath);                 // open the files
            fShaderFile.open(fragmentPath);
            std::stringstream vShaderStream, fShaderStream;
            vShaderStream << vShaderFile.rdbuf();         // copy the whole file into the stream
            fShaderStream << fShaderFile.rdbuf();
            vShaderFile.close();
            fShaderFile.close();
            vertexCode = vShaderStream.str();             // stream -> string
            fragmentCode = fShaderStream.str();
        }
        catch (std::ifstream::failure& e)
        {
            std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << vertexPath << " / " << fragmentPath << std::endl;
        }
        const char* vShaderCode = vertexCode.c_str();     // OpenGL wants a C string
        const char* fShaderCode = fragmentCode.c_str();

        // 2. compile the two shaders
        unsigned int vertex, fragment;
        vertex = glCreateShader(GL_VERTEX_SHADER);        // make an empty vertex shader
        glShaderSource(vertex, 1, &vShaderCode, NULL);    // give it the code
        glCompileShader(vertex);                          // compile it
        checkCompileErrors(vertex, "VERTEX");             // print errors if the GLSL has a mistake

        fragment = glCreateShader(GL_FRAGMENT_SHADER);    // same for the fragment shader
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, "FRAGMENT");

        // 3. link them into one program
        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);
        checkCompileErrors(ID, "PROGRAM");

        glDeleteShader(vertex);                           // linked into the program, not needed anymore
        glDeleteShader(fragment);
    }

    void use() const { glUseProgram(ID); }                // "draw with this shader from now on"

    // setters: find the uniform by name, then send the value
    void setBool(const std::string& name, bool value) const   { glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value); }
    void setInt(const std::string& name, int value) const     { glUniform1i(glGetUniformLocation(ID, name.c_str()), value); }
    void setFloat(const std::string& name, float value) const { glUniform1f(glGetUniformLocation(ID, name.c_str()), value); }
    void setVec2(const std::string& name, const glm::vec2& value) const { glUniform2fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]); }
    void setVec3(const std::string& name, const glm::vec3& value) const { glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]); }
    void setVec3(const std::string& name, float x, float y, float z) const { glUniform3f(glGetUniformLocation(ID, name.c_str()), x, y, z); }
    void setVec4(const std::string& name, const glm::vec4& value) const { glUniform4fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]); }
    void setMat4(const std::string& name, const glm::mat4& mat) const   { glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]); }

private:
    // prints the GLSL error message if compiling or linking failed
    void checkCompileErrors(GLuint shader, std::string type)
    {
        GLint success;
        GLchar infoLog[1024];
        if (type != "PROGRAM")
        {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);          // did it compile?
            if (!success)
            {
                glGetShaderInfoLog(shader, 1024, NULL, infoLog);         // get the error text
                std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << std::endl;
            }
        }
        else
        {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);            // did it link?
            if (!success)
            {
                glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << std::endl;
            }
        }
    }
};
