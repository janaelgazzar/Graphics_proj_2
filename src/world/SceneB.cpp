
#include "SceneB.h"
#include "ModelLibrary.h"
//left -x bed, y 0 floor 2.42 sa2f we z door +ve
void loadSceneB(Scene& s) {
    s.name = "Patient Room";
    s.clearColor = glm::vec3(0.02f, 0.02f, 0.03f); //7awalen el room like from top view
 // x -3.2 le 3.2 z -2.4 le 2.4 men gowa bas fi 0.16 thickness
     //add to scene obj list in back   //model pos roty scale    //ptr lel model da //center 0.0
    s.objects.push_back(makeObject(getModel("patient_room"), glm::vec3(0.0f), 0.0f, 1.0f));  // [0] bec awel 7aga added
    s.objects[0].fixedInPlace = true; //nesabet walls and stuff fe horror mode
    s.bounds = { -2.9f, 2.9f, -2.1f, 2.1f };//x and z as8ar men el walls 3ashan kanet bete8ra2 fehom
    s.sceneMin = glm::vec3(-3.36f, 0.0f, -2.56f); //left floor back 3and el food tray
    s.sceneMax = glm::vec3(3.36f, 2.45f, 2.56f);//right ceiling front used lel views
    s.viewCutaway = glm::vec3(0.16f, 0.1f, 0.16f);//skip da men el views to not just see the walls and ceil               
    s.spawn = glm::vec3(0.6f, 0.0f, 1.2f); //start fein lama a switch rooom                        
                                                                   
    s.spawnYaw = 180.0f; //0 is x 90 z 180 -x -90 -z start facing bed                                       
//models in metre                                 //make obj takes 0 el y and bey7ot el floor height
    s.objects.push_back(makeObject(getModel("bed"),            glm::vec3(-2.136f, 0.0f,  0.022f), 0.0f, 1.0f)); // [1] bec tany item
    s.objects.push_back(makeObject(getModel("room_door"),      glm::vec3( 0.415f, 0.0f,  2.399f), 0.0f, 1.0f));   // [2]cente of it howa el hinge 3ashan n rotate 3edel
    s.objects.push_back(makeObject(getModel("privacy_screen"), glm::vec3(-0.227f, 0.0f,  0.052f), 0.0f, 1.0f));   // [3]
    s.objects.push_back(makeObject(getModel("iv_stand"),       glm::vec3(-2.946f, 0.0f,  0.761f), 0.0f, 1.0f));   // [4]
    s.objects.push_back(makeObject(getModel("heart_monitor"),  glm::vec3(-2.800f, 0.0f,  1.466f), 0.0f, 1.0f));   // [5]
    s.objects.push_back(makeObject(getModel("food_table"),     glm::vec3(-2.300f, 0.0f, -1.370f), -90.0f, 1.0f));  // [6]started basa yemeen x 5alenaha toward z -ve turns cw
    s.objects.push_back(makeObject(getModel("armchair"),       glm::vec3( 1.809f, 0.0f, -1.937f), 0.0f, 1.0f));   // [7]wara yemeen
    s.objects.push_back(makeObject(getModel("sofa"),           glm::vec3( 2.828f, 0.0f,  0.010f), 0.0f, 1.0f));   // [8]3and wall yemeen
    //90 rot so its head -x le z
    s.objects.push_back(makeObject(getModel("pixar_lamp"),     glm::vec3(-2.967f, 0.0f, -0.850f), 90.0f, 1.0f, 0.521f));   // [9]floory awta point fel lamp at height da el howa fo2 comodino
    //splitting 7agat to animate alone amf floor y but bottom of obj here badal el ard el transformation japped around this point el center
    int bulb = (int)s.objects.size();                              //lamp and slight shift to get bulb
    s.objects.push_back(makeObject(getModel("pixar_lamp_bulb"), glm::vec3(-2.967f + 0.046f, 0.0f, -0.850f + 0.081f), 90.0f, 1.0f, 0.521f + 0.321f));
    int cushion = (int)s.objects.size();                            //el fel nos
    s.objects.push_back(makeObject(getModel("sofa_cushion"),    glm::vec3(2.828f + 0.085f, 0.0f, 0.010f - 0.028f), 0.0f, 1.0f, 0.351f));
    s.objects[8].fixedInPlace = true;   // exclude men el swaying h mode
    s.objects[cushion].fixedInPlace = true;                        
    s.objects[9].fixedInPlace = true;
    s.objects[bulb].fixedInPlace = true;
    s.lampObject = bulb;  //bulb lamp and controls light 0 needed fel game file
    s.lampLight  = 0;
    s.moveSpeed      = 2.5f;//diff than config bec as8ar
    s.cameraDistance = 2.2f;
    s.cameraHeight   = 2.0f;   //ceiling 2.42
                                   //for its center, lazem a face it ad eh, cam goes where
    //makeInteractable(object index, object, range, view angle, camera offset from its centre, animation)
    //add to the interactable lst                                           //placeholder
    s.interactables.push_back(makeInteractable(6, s.objects[6], 1.6f, 30.0f, glm::vec3(0.0f),
                                               moveAnim(glm::vec3(0.0f, 0.0f, 1.0f), 1.0f), "Food tray"));
                                               //direction,distance,name 1m z
    s.interactables.back().camTarget = glm::vec3(-2.3f, 0.45f, -0.25f);//what cam looks at and pos is where it stands bec center obj looks wgere we start mesh end up
    s.interactables.back().camPos    = s.interactables.back().camTarget + glm::vec3(1.7f, 1.0f, -1.0f);   //target +offset
    
    s.interactables.push_back(makeInteractable(3, s.objects[3], 1.6f, 35.0f, glm::vec3(2.4f, 0.4f, 0.0f),
                                               moveAnim(glm::vec3(0.0f, 0.0f, 1.0f), 0.9f), "Privacy screen")); 
    s.interactables.back().sound = SOUND_CURTAIN;                  
    s.interactables.push_back(makeInteractable(7, s.objects[7], 1.4f, 30.0f, glm::vec3(0.0f, 0.6f, 1.6f),
                                               swingAnim(30.0f), "Armchair"));//rot 30 and back          
    s.interactables.push_back(makeInteractable(bulb, s.objects[bulb], 1.6f, 30.0f, glm::vec3(0.85f, 0.3f, 0.1f),
                                               colorAnim(glm::vec3(3.0f, 2.7f, 2.1f)), "Lamp")); //fades.shader texturexcolour >1brighter than its texture
    s.interactables.push_back(makeInteractable(cushion, s.objects[cushion], 1.4f, 30.0f, glm::vec3(-1.4f, 0.6f, 0.3f),
                                               scaleAnim(0.35f), "Cushion")); //35%bigger then back
    s.interactables.push_back(makeInteractable(5, s.objects[5], 1.5f, 30.0f, glm::vec3(2.25f, 0.1f, 0.3f),
                                               screenAlarmAnim(glm::vec3(2.5f, 0.15f, 0.15f)), "Heart monitor"));//red screen only
                                               //we resrt after animations
//listof roomlights
    s.lights.dir.direction = glm::vec3(0.9f, -1.0f, 0.3f);//direction light travels which way. coming men fo2 shemal bec travels opposite
    s.lights.dir.ambient   = glm::vec3(0.32f, 0.32f, 0.34f);  //hits kol 7aga equal
    s.lights.dir.diffuse   = glm::vec3(0.52f, 0.52f, 0.54f); //main slightly cool white. face it 0.52 we angle a2al we not facing 0
    s.lights.dir.specular  = glm::vec3(0.2f);//shiny spot on the floor and walls
//shabah lab 5
    glm::vec3 pointLightPositions[NR_POINT_LIGHTS] = {//aray lamp positions
        glm::vec3(-2.9f, 0.85f, -0.6f),  //slightly odam el lamp's bulb beocmes brghtwhen lamp on
        glm::vec3( 1.8f, 1.8f,  -0.5f),  //fo2 el sofa corner
        glm::vec3(-1.8f, 1.8f,   0.4f), //fo2 el sereer
        glm::vec3( 0.8f, 1.8f,   1.6f)  // 3and el bab
    };
    for (int i = 0; i < NR_POINT_LIGHTS; i++) {//loop 3ala kol lamp to give same settins
        s.lights.points[i].constant  = 1.0f;//so light doesnt get infinitely bright lama nekoon orayebeen
        s.lights.points[i].linear    = 0.09f;//fades slowly with distance
        s.lights.points[i].quadratic = 0.032f;//fades asra3 lama neb3ed.from lab 5.50m
        s.lights.points[i].ambient   = glm::vec3(0.02f);//tiny 3ashan el dir light already 3amla el ambient
        s.lights.points[i].diffuse   = glm::vec3(0.22f, 0.23f, 0.26f);//main soft glow blue a3la shwaya so cool white
        s.lights.points[i].specular  = glm::vec3(0.3f);//medium shiny spot
        s.lights.points[i].position  = pointLightPositions[i];//each lamp takes its position men el array fo2
    }
    //flashlight
    s.lights.spot.cutOffDeg      = 10.0f;//within 10 deg its full brightness then fades men 10 to 15
    s.lights.spot.outerCutOffDeg = 15.0f;
    s.lights.spot.constant  = 1.0f;
    s.lights.spot.linear    = 0.09f;
    s.lights.spot.quadratic = 0.032f;//same as above bec its a point light too
    s.lights.spot.ambient   = glm::vec3(0.0f);//no light bara el beam
    s.lights.spot.diffuse   = glm::vec3(0.5f, 0.48f, 0.38f);
    s.lights.spot.specular  = glm::vec3(0.5f);
}
