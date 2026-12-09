target_sources(${CMAKE_PROJECT_NAME} PUBLIC
    "main.cpp"

    # Core
    "../ReClaim/core/Authentication.h"
    "../ReClaim/core/Authentication.c++"
    "../ReClaim/core/ItemManager.h"
    "../ReClaim/core/ItemManager.c++"

    # Models
    "../ReClaim/models/User.h"
    "../ReClaim/models/User.c++"
    "../ReClaim/models/RegNoIndex.h"
    "../ReClaim/models/RegNoIndex.c++"
    "../ReClaim/models/Item.h"
    "../ReClaim/models/Item.c++"
    "../ReClaim/models/Category.h"
    "../ReClaim/models/Category.c++"

    # Data Structures
    "../ReClaim/structures/DynamicArray.h"
    "../ReClaim/structures/DynamicArray.c++"
    "../ReClaim/structures/SinglyLinkedList.h"
    "../ReClaim/structures/SinglyLinkedList.c++"

    # Algorithms
    "../ReClaim/algorithms/BinarySearch.c++"
    "../ReClaim/algorithms/BinarySearch.h"
    "../ReClaim/algorithms/SelectionSort.c++"
    "../ReClaim/algorithms/SelectionSort.h"

    # Utilities
    "../ReClaim/util/FileManager.c++"
    "../ReClaim/util/FileManager.h"
    "../ReClaim/util/password.c++"
    "../ReClaim/util/password.h"

    # Bridge
    "../ReClaim/bridge/AuthenticationBridge.h"
    "../ReClaim/bridge/AuthenticationBridge.c++"
    "../ReClaim/bridge/ItemManagerBridge.h"
    "../ReClaim/bridge/ItemManagerBridge.c++"
    



)

target_compile_features(${CMAKE_PROJECT_NAME} PRIVATE cxx_std_17)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../ReClaim"
)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Quick
    Qt${QT_VERSION_MAJOR}::Qml
)