// ���ɾ�			�ɼ�				���� ������ ��ġ			�纻 ������ ������ ��ġ

xcopy			/y/s			.\Engine\Public\*.*			.\EngineSDK\inc
xcopy			/y				.\Engine\Bin\*.lib			.\EngineSDK\lib
xcopy			/y				.\Engine\Bin\*.dll			.\Client\Bin

xcopy			/y				.\Engine\Bin\ShaderFiles\*.*	.\EngineSDK\hlsl\
xcopy			/y				.\EngineSDK\hlsl\				.\Client\bin\ShaderFiles\