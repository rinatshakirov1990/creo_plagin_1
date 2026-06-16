#include <ProToolkit.h>
#include <ProUtil.h>
#include <ProMdl.h>
#include <ProUICmd.h>
#include <ProMenu.h>

#include <cwchar>
#include <string>
#include <vector>

static volatile int g_terminate_count = 0;

static uiCmdCmdId g_create_model_cmd_id = 0;

static ProFileName MSGFIL = L"msg_user.txt";

/*
    Оставляем старое имя команды.
    Если зелёная кнопка уже привязана к RS_WRITE_MODEL_NAME,
    CMD_NAME пока не меняй.
*/
static char CMD_NAME[] = "RS_WRITE_MODEL_NAME";

static char BUTTON_LABEL[] = "RS_BUTTON_LABEL";
static char BUTTON_HELP[] = "RS_BUTTON_HELP";
static char BUTTON_DESC[] = "RS_BUTTON_DESC";


static void SetErrorMessage(wchar_t errbuf[80], const wchar_t* message)
{
    if (errbuf == nullptr)
    {
        return;
    }

    wcsncpy_s(errbuf, 80, message, _TRUNCATE);
}


// Получаем имя текущей активной модели.
// Например:
// PANEL.PRT -> PANEL
// PANEL.ASM -> PANEL
// PANEL.DRW -> PANEL
static std::wstring GetCurrentSessionModelBaseName()
{
    ProMdl current_model;
    ProMdlName model_name;

    ProError status = ProMdlCurrentGet(&current_model);

    if (status != PRO_TK_NO_ERROR)
    {
        return L"new_model";
    }

    status = ProMdlMdlnameGet(current_model, model_name);

    if (status != PRO_TK_NO_ERROR)
    {
        return L"new_model";
    }

    std::wstring name = model_name;

    // Убираем расширение, если оно есть: .PRT, .ASM, .DRW
    size_t dot_pos = name.find_last_of(L'.');

    if (dot_pos != std::wstring::npos)
    {
        name = name.substr(0, dot_pos);
    }

    if (name.empty())
    {
        return L"new_model";
    }

    return name;
}


// Открываем окно "Создать"
// и имитируем ручной ввод имени файла.
// Важно: используем не только Update, но и Input.
static ProError OpenCreateDialogWithCurrentModelName()
{
    std::wstring current_name = GetCurrentSessionModelBaseName();

    std::wstring macro;

    // 1. Открываем стандартное окно "Создать"
    macro += L"~ Command `ProCmdModelNew` ;";

    // 2. Ставим фокус в поле "Имя файла"
    macro += L"~ FocusIn `new` `InputPanel1` ;";

    // 3. Имитируем именно ручной ввод имени
    macro += L"~ Input `new` `InputPanel1` `" + current_name + L"` ;";

    // 4. Обновляем поле
    macro += L"~ Update `new` `InputPanel1` `" + current_name + L"` ;";

    // Если после проверки всё равно будет сбрасывать имя,
    // раскомментируй эту строку:
    // macro += L"~ Activate `new` `InputPanel1` ;";

    // 5. Убираем фокус из поля
    macro += L"~ FocusOut `new` `InputPanel1` ;";

    std::vector<wchar_t> macro_buffer(macro.begin(), macro.end());
    macro_buffer.push_back(L'\0');

    return ProMacroLoad(macro_buffer.data());
}


// Callback кнопки.
// Срабатывает при нажатии зелёной кнопки.
static int CreateModelButtonAction(
    uiCmdCmdId command,
    uiCmdValue* p_value,
    void* p_push_command_data)
{
    (void)command;
    (void)p_value;
    (void)p_push_command_data;

    ProMdl current_model;
    ProError status = ProMdlCurrentGet(&current_model);

    if (status != PRO_TK_NO_ERROR)
    {
        return -1;
    }

    status = OpenCreateDialogWithCurrentModelName();

    if (status != PRO_TK_NO_ERROR)
    {
        return -1;
    }

    return 0;
}


// Кнопка активна только если есть активная модель
static uiCmdAccessState CreateModelButtonAccess(uiCmdAccessMode access_mode)
{
    (void)access_mode;

    ProMdl current_model;
    ProError status = ProMdlCurrentGet(&current_model);

    if (status != PRO_TK_NO_ERROR)
    {
        return ACCESS_UNAVAILABLE;
    }

    return ACCESS_AVAILABLE;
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

    ProError status = ProCmdActionAdd(
        CMD_NAME,
        (uiCmdCmdActFn)CreateModelButtonAction,
        uiCmdPrioDefault,
        (uiCmdAccessFn)CreateModelButtonAccess,
        PRO_B_TRUE,
        PRO_B_TRUE,
        &g_create_model_cmd_id);

    if (status != PRO_TK_NO_ERROR)
    {
        SetErrorMessage(errbuf, L"Cannot add TOOLKIT command");
        return -1;
    }

    status = ProCmdDesignate(
        g_create_model_cmd_id,
        BUTTON_LABEL,
        BUTTON_HELP,
        BUTTON_DESC,
        MSGFIL);

    if (status != PRO_TK_NO_ERROR)
    {
        SetErrorMessage(errbuf, L"Cannot designate TOOLKIT command");
        return -1;
    }

    return PRO_TK_NO_ERROR;
}


extern "C" __declspec(dllexport) void user_terminate()
{
    ++g_terminate_count;
}









































//#include <ProToolkit.h>
//#include <ProUtil.h>
//#include <ProMdl.h>
//#include <ProUICmd.h>
//#include <ProMenu.h>
//
//#include <cwchar>
//#include <string>
//#include <vector>
//
//static volatile int g_terminate_count = 0;
//
//static uiCmdCmdId g_create_model_cmd_id = 0;
//
//static ProFileName MSGFIL = L"msg_user.txt";
//
///*
//    Оставляем старое имя команды.
//    Если зелёная кнопка уже привязана к RS_WRITE_MODEL_NAME,
//    CMD_NAME пока не меняй.
//*/
//static char CMD_NAME[] = "RS_WRITE_MODEL_NAME";
//
//static char BUTTON_LABEL[] = "RS_BUTTON_LABEL";
//static char BUTTON_HELP[] = "RS_BUTTON_HELP";
//static char BUTTON_DESC[] = "RS_BUTTON_DESC";
//
//
//static void SetErrorMessage(wchar_t errbuf[80], const wchar_t* message)
//{
//    if (errbuf == nullptr)
//    {
//        return;
//    }
//
//    wcsncpy_s(errbuf, 80, message, _TRUNCATE);
//}
//
//
//// Получаем имя текущей активной модели.
//// Например:
//// PANEL.PRT -> PANEL
//// PANEL.ASM -> PANEL
//// PANEL.DRW -> PANEL
//static std::wstring GetCurrentSessionModelBaseName()
//{
//    ProMdl current_model;
//    ProMdlName model_name;
//
//    ProError status = ProMdlCurrentGet(&current_model);
//
//    if (status != PRO_TK_NO_ERROR)
//    {
//        return L"new_model";
//    }
//
//    status = ProMdlMdlnameGet(current_model, model_name);
//
//    if (status != PRO_TK_NO_ERROR)
//    {
//        return L"new_model";
//    }
//
//    std::wstring name = model_name;
//
//    // Убираем расширение, если оно есть: .PRT, .ASM, .DRW
//    size_t dot_pos = name.find_last_of(L'.');
//
//    if (dot_pos != std::wstring::npos)
//    {
//        name = name.substr(0, dot_pos);
//    }
//
//    if (name.empty())
//    {
//        return L"new_model";
//    }
//
//    return name;
//}
//
//
//// Открываем окно "Создать"
//// и подставляем имя текущей модели.
////
//// ВАЖНО:
//// Сначала открываем окно,
//// потом реально переключаем подтип на "Листовая деталь"
//// через точную строку из твоего mapkey:
////
//// ~ Select `new` `part` 1 `Sheetmetal`;
////
//// И только потом подставляем имя PANEL.
//// Это обход бага, когда Creo при прямом выборе "Сборка"
//// сбрасывает имя на asm0001.
//static ProError OpenCreateDialogWithCurrentModelName()
//{
//    std::wstring current_name = GetCurrentSessionModelBaseName();
//
//    std::wstring macro;
//
//    // 1. Открываем стандартное окно "Создать"
//    macro += L"~ Command `ProCmdModelNew` ;";
//
//    // 2. Точное переключение на "Листовая деталь" из твоего mapkey
//    macro += L"~ Select `new` `part` 1 `Sheetmetal`;";
//
//    // 3. После переключения подставляем имя текущей модели
//    macro += L"~ FocusIn `new` `InputPanel1` ;";
//    macro += L"~ Update `new` `InputPanel1` `" + current_name + L"` ;";
//    macro += L"~ FocusOut `new` `InputPanel1` ;";
//
//    std::vector<wchar_t> macro_buffer(macro.begin(), macro.end());
//    macro_buffer.push_back(L'\0');
//
//    return ProMacroLoad(macro_buffer.data());
//}
//
//
//// Callback кнопки.
//// Срабатывает при нажатии зелёной кнопки.
//static int CreateModelButtonAction(
//    uiCmdCmdId command,
//    uiCmdValue* p_value,
//    void* p_push_command_data)
//{
//    (void)command;
//    (void)p_value;
//    (void)p_push_command_data;
//
//    ProMdl current_model;
//    ProError status = ProMdlCurrentGet(&current_model);
//
//    if (status != PRO_TK_NO_ERROR)
//    {
//        return -1;
//    }
//
//    status = OpenCreateDialogWithCurrentModelName();
//
//    if (status != PRO_TK_NO_ERROR)
//    {
//        return -1;
//    }
//
//    return 0;
//}
//
//
//// Кнопка активна только если есть активная модель
//static uiCmdAccessState CreateModelButtonAccess(uiCmdAccessMode access_mode)
//{
//    (void)access_mode;
//
//    ProMdl current_model;
//    ProError status = ProMdlCurrentGet(&current_model);
//
//    if (status != PRO_TK_NO_ERROR)
//    {
//        return ACCESS_UNAVAILABLE;
//    }
//
//    return ACCESS_AVAILABLE;
//}
//
//
//extern "C" __declspec(dllexport) int user_initialize(
//    int argc,
//    char* argv[],
//    char* version,
//    char* build,
//    wchar_t errbuf[80])
//{
//    (void)argc;
//    (void)argv;
//    (void)version;
//    (void)build;
//
//    if (errbuf != nullptr)
//    {
//        errbuf[0] = L'\0';
//    }
//
//    ProError status = ProCmdActionAdd(
//        CMD_NAME,
//        (uiCmdCmdActFn)CreateModelButtonAction,
//        uiCmdPrioDefault,
//        (uiCmdAccessFn)CreateModelButtonAccess,
//        PRO_B_TRUE,
//        PRO_B_TRUE,
//        &g_create_model_cmd_id);
//
//    if (status != PRO_TK_NO_ERROR)
//    {
//        SetErrorMessage(errbuf, L"Cannot add TOOLKIT command");
//        return -1;
//    }
//
//    status = ProCmdDesignate(
//        g_create_model_cmd_id,
//        BUTTON_LABEL,
//        BUTTON_HELP,
//        BUTTON_DESC,
//        MSGFIL);
//
//    if (status != PRO_TK_NO_ERROR)
//    {
//        SetErrorMessage(errbuf, L"Cannot designate TOOLKIT command");
//        return -1;
//    }
//
//    return PRO_TK_NO_ERROR;
//}
//
//
//extern "C" __declspec(dllexport) void user_terminate()
//{
//    ++g_terminate_count;
//}