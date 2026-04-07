#include "container.h"
#include "renderer/shader_manager.h"

float cube[] = {0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f,  
                1.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f,  
                0.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f,  

                1.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f,  
                1.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 
                0.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f,  

                0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f,

                0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f,
                0.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f,

                0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f,
                0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f,
                1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f,

                1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f,
                1.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f,
                0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f,

                0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
                1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
                0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,

                1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
                1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
                0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,

                1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f,

                1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f,
                1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f,

                0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 
                1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 
                0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,

                0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 
                1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 
                1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f

};

void Container::render() {
  shader.useShader();
  glBindVertexArray(VAO);
  glDrawArrays(GL_TRIANGLES, 0, sizeof(cube)/sizeof(float));
}

void Container::makeModel() {
  shader.createProgram();
  shader.setVertex("../res/shader/planeShader.vs");
  shader.setFragment("../res/shader/planeShader.fs");
  shader.createShader();

  int dataSize = sizeof(cube) / sizeof(float);
  glGenVertexArrays(1, &VAO);
  glBindVertexArray(VAO);

  glGenBuffers(1, &VBO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);

  glBufferData(GL_ARRAY_BUFFER, dataSize * sizeof(float), NULL, GL_STATIC_DRAW);
  float *data = (float *)glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
  for (int i = 0; i != dataSize/6; i++) {
    *data = (cube[i * 6] * dimension.x) + origin.x;
    data++;
    *data = (cube[(i * 6) + 1] * dimension.y) + origin.y;
    data++;
    *data = (cube[(i * 6) + 2] * dimension.z) + origin.z;
    data++;
    *data = cube[(i * 6) + 3];
    data++;
    *data = cube[(i * 6) + 4];
    data++;
    *data = cube[(i * 6) + 5];
    data++;
  }
  glUnmapBuffer(GL_ARRAY_BUFFER);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), 0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3*sizeof(float)));
  glEnableVertexAttribArray(1);
}

void Container::shutdown_opengl() {
  glDeleteBuffers(1, &VBO);
  glDeleteVertexArrays(1, &VAO);
}
