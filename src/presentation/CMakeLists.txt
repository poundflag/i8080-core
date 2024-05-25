project(presentation)

add_library(${PROJECT_NAME} cpu_status_interactor.c cpu_bus_interactor.c)

target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/)