target_sources(Gorgon
    PUBLIC
    FILE_SET HEADERS
    BASE_DIRS "${PROJECT_SOURCE_DIR}/Source"
    FILES
        Entity.h
        EntityAllocator.h
        IPool.h
        IScriptable.h
        Pool.h
        ScriptPool.h
        World.h
)

target_sources(Gorgon
    PRIVATE
        EntityAllocator.cpp
        IScriptable.cpp
        ScriptPool.cpp
        World.cpp
)
