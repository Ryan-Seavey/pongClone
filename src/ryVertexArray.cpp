//
// Created by ryanseavey on 11/5/24.
//

#include <GL/glew.h>
#include "../include/ryVertexArray.hpp"

ryVertexArray::ryVertexArray(const float *verts, unsigned int numVerts, const unsigned int *indicies,
                             unsigned int numInds)
                             : numVerticies_{numVerts}
                             , numIndicies_{numInds}{
    //create vertex Array
    glGenVertexArrays(1, &vertexArray_);
    glBindVertexArray(vertexArray_);

    //create vertex buffer
    glGenBuffers(1, &vertexBuffer_);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer_);
    glBufferData(
            GL_ARRAY_BUFFER, //the type
            numVerts * 5 * sizeof(float), //bytes to copy
            verts, //source to copy from
            GL_STATIC_DRAW //How will we use it?
            );

    //create index buffer
    glGenBuffers(1, &indexBuffer_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer_);
    glBufferData(
            GL_ELEMENT_ARRAY_BUFFER, //index buffer
            numInds * sizeof(unsigned), //Size of
            indicies, GL_STATIC_DRAW
            );

    //give these vertices attributes!
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
            0, //attribute index
            3, //number of components
            GL_FLOAT, //type thereof
            GL_FALSE, //(integral types?)
            sizeof(float) * 8, //stride (size of each vertex)
            nullptr //offset from start of vertex
            );
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
            1, //attribute index
            2, //number of components
            GL_FLOAT, //type thereof
            GL_FALSE, //(integral types?)
            sizeof(float) * 8, //stride (size of each vertex)
            (void *) (sizeof(float) * 3) //offset from start of vertex
    );
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
            2,
            2,
            GL_FLOAT,
            GL_FALSE,
            8 * sizeof(float),
            (void*)(sizeof(float *) * 6)
            );
}

ryVertexArray::~ryVertexArray() {
    glDeleteBuffers(1, &vertexBuffer_);
    glDeleteBuffers(1, &indexBuffer_);
    glDeleteVertexArrays(1, &vertexArray_);
}

void ryVertexArray::setActive() {
    glBindVertexArray(vertexArray_);
}
