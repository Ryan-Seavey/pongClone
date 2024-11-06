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
