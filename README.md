# Z6551 ACIA CORE

A 6551 ACIA simulator, written in C

This is a library / submodule, designed to be compiled with your project using CMake.

To see it in action, take a look at my [6551 emulator](https://github.com/Arnaud-Le-Cossec/z6551-emulator)

## CMAKE integration

Here is your typical CMAKE project structure 

```
myProject
├── CMakeLists.txt (3)
├── README.md
├── src/
│   ├── CMakeLists.txt (4)
│   └── main.c
├── include/
│   └── main.h
├── lib/
│   ├── CMakeLists.txt (2)
│   └── z6551-acia-core (1)
│       ├── src/
│       ├── include/
│       ├── CMakeLists.txt
│       └── README.md
└── test/
    └── ...
```

### Steps:

- **Copy** this repository in your project (**1**) (for example in a `lib` folder). ***Using a submodule is highly recommended***
- **Include** the folder all parent `CMakeLists.txt`. For example: 
    - In file (**2**), add this line:
        ```cmake
        add_subdirectory(z6551-acia-core)
        ```
    - In file (**3**), add this line:
        ```cmake
        add_subdirectory(lib)
        ```
- **Link** the library to your project
    - In file (**4**), add this line:
        ```cmake
        target_link_libraries(myProject PRIVATE z6551_core)
        ```

### Result:

Your root `CMakeLists.txt` (**3**) should look like this :

```cmake
cmake_minimum_required(VERSION 3.10)
project(myProject LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_subdirectory(src)
add_subdirectory(libs) # <- We added this line
```

And the source `CMakeLists.txt` (**4**) should look like this :

```cmake
add_executable(myProject
    main.c
)

target_include_directories(myProject PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(myProject PRIVATE z6551_core) # <- We added this line
```

From now on you should be able to compile your project with the library. `z6551.h` should be visible from anywhere in the project.

## Usage example:

Here is a quick usage example in C

```c
#include "z6551.h"

int main(int argc,char ** argv) {

    ...

    /*Create components*/
    z6551_acia_t acia_s;
    z6551_init(&acia_s);

    /*Reset acia*/
    z6551_reset(&acia_s);

    /*Emulation loop*/
    while(1){

        ...

        if (z6551_step(&acia_s) != 0){
        }

        /*Exit condition*/
        // Implement your own logic here

    }

    free(memory_space);
    return 0;
}
```

## API

### Structure

This library relies on the `z6551_acia_t` structure found in `z6551.h`. Here is a breakdown of its composition:

> **Note:** members of the structure starting with `_` are considered private. It is advised to not use them as they can have unexpected behevior and change without notice between versions.

### Public Functions

- **`z6551_init`**

    > **Note:** this function is a placeholder for the future. Currently it does nothing.

    Initialise the ACIA structure. Called once. Should be followed by a `z6551_reset`

    Inputs:
    - `acia_s` ACIA structure pointer 

    ```c
    void z6551_init(z6551_acia_t* acia_s, uint8_t* memory_ptr);
    ```
- **`z6551_reset`**

    Reset the ACIA (equivalent to trigger the RES/pin 4 on a real 6551)

    Inputs:
    - `acia_s` ACIA structure pointer

    ```c
    void z6551_reset(z6551_acia_t* acia_s);
    ```

- **`z6551_step`**

    Simulate one clock cycle

    Inputs:
    - `acia_s` acia structure pointer

    Returns:
    - number of clock cycles spent (always 1)

    ```c
    int z6551_step(z6551_acia_t* acia_s);
    ```

## Licence

Copyright © 2026 Arnaud LE COSSEC

MIT licence. See [licence file](./LICENCE.md) for details