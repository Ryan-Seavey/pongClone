//
// Created by ryanseavey on 11/5/24.
//

#ifndef MORTALKOMBATR_RYVERTEXARRAY_HPP
#define MORTALKOMBATR_RYVERTEXARRAY_HPP


class ryVertexArray {
public:
    ryVertexArray(const float verts[], unsigned numVerts,
                  const unsigned int indicies[], unsigned numInds);
    ~ryVertexArray();

    //set this as the active vertex array for drawing
    void setActive() { glBindVertexArray(vertexArray_); };

    unsigned numIndicies() const{ return numIndicies_; };
    unsigned numVerticies() const { return numVerticies_; }

private:
    unsigned numVerticies_;
    unsigned numIndicies_;
    unsigned vertexBuffer_;
    unsigned indexBuffer_;
    unsigned vertexArray_;
};


#endif //MORTALKOMBATR_RYVERTEXARRAY_HPP
