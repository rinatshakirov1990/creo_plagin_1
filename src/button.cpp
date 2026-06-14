#include <ProToolkit.h>
#include <ProUtil.h>
#include <ProMdl.h>
#include <fstream>
#include <cwchar>

static volatile int g_terminate_count = 0;

static void WriteCurrentModelNameToTxt()
{
    ProMdl current_model;
    ProMdlName model_name;

    ProError status = ProMdlCurrentGet(&current_model);

    std::wofstream file("C:\\C++\\creo12\\button\\current_model.txt");

    if (!file.is_open())
    {
        return;
    }

    if (status != PRO_TK_NO_ERROR)
    {
        file << L"no current model";
        return;
    }
    status = ProMdlMdlnameGet(current_model, model_name);

    if (status != PRO_TK_NO_ERROR)
    {
        file << L"Cannot get model name";
        return;
    }

    file << model_name;
}

extern "C" __declspec(dllexport) int user_initialize(
    int argc,
    char* argv[],
    char* version,
    char* build,
    wchar_t errbuf[80])
{
    (void)argc;
    (void)argv;
    (void)version;
    (void)build;

    if (errbuf != nullptr)
    {
        errbuf[0] = L'\0';
    }

    int creo_wchar_size = 0;
    ProWcharSizeVerify(sizeof(wchar_t), &creo_wchar_size);

    WriteCurrentModelNameToTxt();
    return PRO_TK_NO_ERROR;
}

extern "C" __declspec(dllexport) void user_terminate()
{
    ++g_terminate_count;
}
