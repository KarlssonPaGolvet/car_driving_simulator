#include "Car.h"
#include "Map.h"


class AICar : public Car {
    Map* map;

public:
    AICar(Model* const  model, Map* const map, double speed, vec3 const color, Shader const mainShader, Shader const shadowShader){
        // Figure out where to randomly position it from maps internal road network grid
        
        // Car(model, /*position*/, color, mainShader, shadowShader);
        // SetRotation(/*angleRad*/);
    }

};