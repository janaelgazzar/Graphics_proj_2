
#include "ModelLibrary.h"
#include "Texture.h"
#include <map>
#include <iostream>

static std::map<std::string, Model*> models;    // name -> loaded model

static void addModel(const std::string& name, Model* model) {
    if (models.count(name)) {                                    //it should be zero if theres niw models of thessame name 
        std::cout << "WARNING: model name used twice: " << name << std::endl;
        return;
    }
    models[name] = model;                                        // remember it under its name
}

static void loadModel(const std::string& name, const std::string& path) {
    addModel(name, new Model(path));                             // load it 
}


void loadAllModels() {
    
    loadModel("player", ASSET_DIR "models/player/player.obj");   

    // scene A
    loadModel("corridor",          ASSET_DIR "models/sceneA/corridor/corridor.obj");
    loadModel("elevator",          ASSET_DIR "models/sceneA/elevator/elevator.obj");
    loadModel("hospital_door",     ASSET_DIR "models/sceneA/hospital_door/hospital_door.obj");
    loadModel("wheelchair",        ASSET_DIR "models/sceneA/wheelchair/wheelchair.obj");
    loadModel("stretcher",         ASSET_DIR "models/sceneA/stretcher/stretcher.obj");
    loadModel("benches",           ASSET_DIR "models/sceneA/benches/benches.obj");
    loadModel("trash_can",         ASSET_DIR "models/sceneA/trash_can/trash_can.obj");
    loadModel("trash_can_lid",     ASSET_DIR "models/sceneA/trash_can/trash_can_lid.obj");   // same model, lid split off so it can open
    loadModel("sanitizer_station", ASSET_DIR "models/sceneA/sanitizer_station/sanitizer_station.obj");
    loadModel("fire_extinguisher", ASSET_DIR "models/sceneA/fire_extinguisher/fire_extinguisher.obj");

    // scene B
    loadModel("patient_room",      ASSET_DIR "models/sceneB/room/room.obj");
    loadModel("bed",               ASSET_DIR "models/sceneB/bed/bed.obj");
    loadModel("room_door",         ASSET_DIR "models/sceneB/door/door.obj");
    loadModel("privacy_screen",    ASSET_DIR "models/sceneB/privacy_screen/privacy_screen.obj");
    loadModel("iv_stand",          ASSET_DIR "models/sceneB/iv_stand/iv_stand.obj");
    loadModel("heart_monitor",     ASSET_DIR "models/sceneB/heart_monitor/heart_monitor.obj");
    loadModel("food_table",        ASSET_DIR "models/sceneB/food_table/food_table.obj");
    loadModel("armchair",          ASSET_DIR "models/sceneB/armchair/armchair.obj");
    loadModel("sofa",              ASSET_DIR "models/sceneB/sofa/sofa.obj");
    loadModel("sofa_cushion",      ASSET_DIR "models/sceneB/sofa/sofa_cushion.obj");   // middle cushion, split off so it can puff up
    loadModel("pixar_lamp",        ASSET_DIR "models/sceneB/pixar_lamp/pixar_lamp.obj");   // desk lamp, stands on the bedside cabinet
    loadModel("pixar_lamp_bulb",   ASSET_DIR "models/sceneB/pixar_lamp/pixar_lamp_bulb.obj");   // its bulb, split off so only the bulb glows
}

Model* getModel(const std::string& name) {
    if (!models.count(name)) return nullptr;                     // not loaded
    return models[name];
}
