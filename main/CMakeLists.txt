idf_component_register(
    SRCS 
    "main.cpp" 
    "model/AntTile.cpp"
    "model/QueenAntTile.cpp"
    "model/AntEggTile.cpp"
    "model/FoodTile.cpp"
    "model/Tile.cpp"
    "model/TileElement.cpp"
    "model/ProbabilityTable.cpp"
    "model/Vector2D.cpp"
    "model/AntUtils.cpp"
    "controller/LED_controller.cpp"
    "controller/SimulationController.cpp"
    
    INCLUDE_DIRS "." "../include" "../include/model" "../include/controller"
)
