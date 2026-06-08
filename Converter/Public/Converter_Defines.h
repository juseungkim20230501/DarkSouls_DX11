#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <Windows.h>
#include <DirectXMath.h>
#include <fstream>
#include <iostream>

#include "Assimp/Importer.hpp"
#include "Assimp/scene.h"
#include "Assimp/postprocess.h"

#include "json.hpp"
using json = nlohmann::json;

using namespace DirectX;
using namespace std;

#include "Converter_Enum.h"
#include "Converter_Struct.h"