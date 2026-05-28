#include "ModelConverter.h"

using namespace Converter;

int main(int argc, char* argv[])
{
	if (argc != 4)
	{
		std::cout << "Usage: Converter.exe <input.fbx> <output.bin> <nonanim|anim>" << std::endl;
		return 1;
	}

	MODEL eType = (std::string(argv[3]) == "anim") ? MODEL::ANIM : MODEL::NONANIM;

	CModelConverter converter;
	if (!converter.Convert(argv[1], argv[2], eType))
	{
		std::cerr << "[Converter] Conversion failed." << std::endl;
		return 1;
	}

	return 0;
}
