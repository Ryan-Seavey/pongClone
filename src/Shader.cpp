//
// Created by ryanseavey on 11/6/24.
//

#include <fstream>
#include <SDL2/SDL_log.h>
#include <sstream>
#include "../include/Shader.hpp"

bool Shader::compileShader(const std::string &fileName, GLenum shaderType, GLuint &outShader) {
    std::ifstream shaderFile(fileName);
    if(not shaderFile.is_open()){
        SDL_Log("Shader file not found: %s", fileName.c_str());
        return false;
    }
    std::stringstream streamy;
    streamy << shaderFile.rdbuf();
    std::string content = streamy.str();
    const char * content_c_str = content.c_str();
    outShader = glCreateShader(shaderType);

    glShaderSource(outShader, 1 , &(content_c_str), nullptr);
    glCompileShader(outShader);

    if(not isCompiled(outShader)){
        SDL_Log("Failed to compile shader %s", fileName.c_str());
        return false;
    }
    return true;
}

bool Shader::isCompiled(GLuint shader) {
    GLint status;
    //get the compile status
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if(status == GL_TRUE) return true;
    char buffer[512];
    memset(buffer, 0, 512);
    glGetShaderInfoLog(shader, 511, nullptr, buffer);
    SDL_Log("GLSL Compile Failed:\n%s", buffer);
    return false;
}

bool Shader::load(const std::string &vertName, const std::string &fragName) {
    if(    not compileShader(vertName, GL_VERTEX_SHADER, vertShader_) ||
            not compileShader(fragName, GL_FRAGMENT_SHADER, fragShader_)){
        SDL_Log("A shader failed to compile in load()!");
    }
    shader_ = glCreateProgram();
    glAttachShader(shader_, vertShader_);
    glAttachShader(shader_,fragShader_);
    glLinkProgram(shader_);
    return isValidProgram();
}

bool Shader::isValidProgram() {
    GLint status;
    //get the compile status
    glGetProgramiv(shader_, GL_LINK_STATUS, &status);
    if(status == GL_TRUE) return true;
    char buffer[512];
    memset(buffer, 0, 512);
    glGetProgramInfoLog(shader_, 511, nullptr, buffer);
    SDL_Log("Shader Linking Failed:\n%s", buffer);
    return false;
}

void Shader::setActive() {
    glUseProgram(shader_);
}

void Shader::unload() {
    glDeleteProgram(shader_);
    glDeleteShader(vertShader_);
    glDeleteShader(fragShader_);
}

Shader::~Shader() {
    unload();
}

Shader::Shader(const std::string &fileName, GLenum shaderType, GLuint &outShader) {
    compileShader(fileName, shaderType, outShader);
}
