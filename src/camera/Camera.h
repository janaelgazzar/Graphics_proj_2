#pragma once //betkhaly el file maykonsh mawgod marten f nafs el build
#include <glm/glm.hpp>

enum CameraMode { FIRST_PERSON, THIRD_PERSON };

extern CameraMode cameraMode;
extern glm::vec3 cameraPos;       
extern glm::vec3 cameraTarget;
extern glm::vec3 cameraUp;
extern glm::vec3 shakeOffset; //for horror
extern bool useOrtho;
extern float orthoNear;          
extern glm::vec2 orthoNeed;

void toggleCameraMode();                       
void updateCamera();                          
glm::mat4 getViewMatrix();                    
glm::mat4 getProjectionMatrix(float aspect); 