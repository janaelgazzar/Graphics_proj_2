#pragma once
#include <glad/glad.h>          
#include <glm/glm.hpp>           
#include <string>
#include <fstream>               
#include <sstream>               
#include <iostream>

 //Vertex shader: runs once per vertex, the corners of the triangles and decides where each one goes on screen
 //Fragment shader: runs once per pixel, decides what colour each pixel is

class Shader
{
public:
    unsigned int ID;//the program ID that OpenGL uses to refer to this shader program

    Shader(const char* vertexPath, const char* fragmentPath) //constructor: takes the paths to the two shader files, compiles them and links them into a program
    {
        //1.read the shader source code from the files
        std::string vertexCode;
        std::string fragmentCode;
        std::ifstream vShaderFile;
        std::ifstream fShaderFile;
        vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);//make a missing file throw an error
        fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        try //open the files and read them into strings
        {
            vShaderFile.open(vertexPath);                
            fShaderFile.open(fragmentPath);
            std::stringstream vShaderStream, fShaderStream;//create string streams to hold the file contents
            vShaderStream << vShaderFile.rdbuf();//copy the whole file into the stream
            fShaderStream << fShaderFile.rdbuf();
            vShaderFile.close();//close the files
            fShaderFile.close();
            vertexCode = vShaderStream.str();//convert the stream into a string
            fragmentCode = fShaderStream.str();
        }
        catch (std::ifstream::failure& e)//if the file couldn't be read, print an error
        {
            std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << vertexPath << " / " << fragmentPath << std::endl;
        }
        const char* vShaderCode = vertexCode.c_str();//convert the string into a C-style string for OpenGL
        const char* fShaderCode = fragmentCode.c_str();

        //2.compile the two shaders
        unsigned int vertex, fragment;//the two shader objects
        vertex = glCreateShader(GL_VERTEX_SHADER);//make an empty vertex shader
        glShaderSource(vertex, 1, &vShaderCode, NULL);//give it the code
        glCompileShader(vertex);//compile it
        checkCompileErrors(vertex, "VERTEX");

        fragment = glCreateShader(GL_FRAGMENT_SHADER);//same for the fragment shader
        glShaderSource(fragment, 1, &fShaderCode, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, "FRAGMENT");

        //3.link them into one program
        ID = glCreateProgram();//make an empty program
        glAttachShader(ID, vertex);//attach the vertex shader to it
        glAttachShader(ID, fragment);//attach the fragment shader to it
        glLinkProgram(ID);//link the program
        checkCompileErrors(ID, "PROGRAM");//check for linking errors

        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    void use() const { glUseProgram(ID); }//activate the shader program

    //setters
    void setBool(const std::string& name, bool value) const   { glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value); }
    void setInt(const std::string& name, int value) const     { glUniform1i(glGetUniformLocation(ID, name.c_str()), value); }
    void setFloat(const std::string& name, float value) const { glUniform1f(glGetUniformLocation(ID, name.c_str()), value); }
    void setVec2(const std::string& name, const glm::vec2& value) const { glUniform2fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]); }
    void setVec3(const std::string& name, const glm::vec3& value) const { glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]); }
    void setVec3(const std::string& name, float x, float y, float z) const { glUniform3f(glGetUniformLocation(ID, name.c_str()), x, y, z); }
    void setVec4(const std::string& name, const glm::vec4& value) const { glUniform4fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]); }
    void setMat4(const std::string& name, const glm::mat4& mat) const   { glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]); }

private:
    //prints the GLSL error message if compiling or linking failed
    void checkCompileErrors(GLuint shader, std::string type)
    {
        GLint success;
        GLchar infoLog[1024];
        if (type != "PROGRAM")
        {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);//did it compile?
            if (!success)
            {
                glGetShaderInfoLog(shader, 1024, NULL, infoLog);//get the error text
                std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << std::endl;
            }
        }
        else
        {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);//did it link?
            if (!success)
            {
                glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << std::endl;
            }
        }
    }
};
