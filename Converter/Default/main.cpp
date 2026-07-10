#include "ModelConverter.h"
#include <filesystem>

using namespace Converter;
namespace fs = std::filesystem;

int main(int argc, char* argv[])
{
	// 단일 변환 (NONANIM): Converter.exe <input.fbx> <output.bin> nonanim
	// 단일 변환 (ANIM):    Converter.exe <input.fbx> <output.bin> anim [<anim_folder>]
	// 단일 변환 (MAP):     Converter.exe <input.fbx> <output.bin> map     (UV2/라이트맵 포함)
	if (argc >= 4 && std::string(argv[1]) != "-upgrade" && std::string(argv[3]) != "navmesh" && std::string(argv[3]) != "collision")
	{
		MODEL eType = (std::string(argv[3]) == "anim") ? MODEL::ANIM
		            : (std::string(argv[3]) == "map")  ? MODEL::MAP
		            : MODEL::NONANIM;
		const char* pAnimFolder = (argc >= 5 && eType == MODEL::ANIM) ? argv[4] : nullptr;

		CModelConverter converter;
		if (!converter.Convert(argv[1], argv[2], eType, pAnimFolder))
		{
			std::cerr << "[Converter] Conversion failed." << std::endl;
			return 1;
		}
		return 0;
	}

	// Navmesh 변환: Converter.exe <input.fbx> <output.bin> navmesh
	if (argc == 4 && std::string(argv[3]) == "navmesh")
	{
		CModelConverter converter;
		if (!converter.Convert_Navigation(argv[1], argv[2]))
		{
			std::cerr << "[Converter] Navigation conversion failed." << std::endl;
			return 1;
		}
		return 0;
	}

	// Collision 변환: Converter.exe <input.fbx> <output.bin> collision
	if (argc == 4 && std::string(argv[3]) == "collision")
	{
		CModelConverter converter;
		if (!converter.Convert_Collision(argv[1], argv[2]))
		{
			std::cerr << "[Converter] Collision conversion failed." << std::endl;
			return 1;
		}
		return 0;
	}

	// 디렉토리 일괄 업그레이드: Converter.exe -upgrade <bin_dir>
	if (argc == 3 && std::string(argv[1]) == "-upgrade")
	{
		int iSuccess = 0, iFail = 0;

		for (auto& entry : fs::directory_iterator(argv[2]))
		{
			if (entry.path().extension() != ".bin")
				continue;

			std::string path = entry.path().string();
			std::string tmp  = path + ".tmp";

			CModelConverter converter;
			if (converter.Upgrade(path.c_str(), tmp.c_str()))
			{
				fs::rename(tmp, path);
				std::cout << "[Upgrade] OK : " << entry.path().filename() << std::endl;
				++iSuccess;
			}
			else
			{
				fs::remove(tmp);
				std::cerr << "[Upgrade] SKIP: " << entry.path().filename() << std::endl;
				++iFail;
			}
		}

		std::cout << "[Upgrade] Done. Success=" << iSuccess << " Skip/Fail=" << iFail << std::endl;
		return 0;
	}

	std::cout << "Usage:" << std::endl;
	std::cout << "  NONANIM : Converter.exe <input.fbx> <output.bin> nonanim" << std::endl;
	std::cout << "  ANIM    : Converter.exe <input.fbx> <output.bin> anim [<anim_folder>]" << std::endl;
	std::cout << "  Navmesh   : Converter.exe <input.fbx> <output.bin> navmesh" << std::endl;
	std::cout << "  Collision : Converter.exe <input.fbx> <output.bin> collision" << std::endl;
	std::cout << "  Upgrade   : Converter.exe -upgrade <bin_dir>" << std::endl;
	return 1;
}
