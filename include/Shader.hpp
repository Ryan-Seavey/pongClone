//
// Created by ryanseavey on 11/6/24.
//

#ifndef MORTALKOMBATR_SHADER_HPP
#define MORTALKOMBATR_SHADER_HPP


#include <string>
#include <GL/glew.h>

class Shader {
public:
    Shader() = default;
    Shader(const std::string& fileName, GLenum shaderType, GLuint& outShader);
    ~Shader();

    bool load(const std::string& vertName, const std::string& fragName);
    void unload();
    void setActive();

private:

    bool compileShader (const std::string& fileName, GLenum shaderType, GLuint& outShader);
    bool isCompiled(GLuint shader);
    bool isValidProgram();
    GLuint vertShader_;
    GLuint fragShader_;
    GLuint shader_;
};


#endif //MORTALKOMBATR_SHADER_HPP
