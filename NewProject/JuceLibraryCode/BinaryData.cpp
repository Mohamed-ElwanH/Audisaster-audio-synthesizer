/* ==================================== JUCER_BINARY_RESOURCE ====================================

   This is an auto-generated file: Any edits you make may be overwritten!

*/

#include <cstring>

namespace BinaryData
{

//================== LastSession.json ==================
static const unsigned char temp_binary_data_0[] =
"{\r\n"
"  \"LastFile\": \"C:\\\\Users\\\\yosef\\\\OneDrive\\\\Desktop\\\\\xd8\xa7\xd8\xb9\xd8\xb1\xd8\xb9\xd8\xb1\xd8\xb9\xd8\xb1\xd8\xb9\xd8\xb1\xd8\xb9\xd8\xb1.mp3\",\r\n"
"  \"LastMuted\": false,\r\n"
"  \"LastLooping\": false,\r\n"
"  \"LastPosition\": 0.0,\r\n"
"  \"LastVolume\": 1.0\r\n"
"}";

const char* LastSession_json = (const char*) temp_binary_data_0;


const char* getNamedResource (const char* resourceNameUTF8, int& numBytes);
const char* getNamedResource (const char* resourceNameUTF8, int& numBytes)
{
    unsigned int hash = 0;

    if (resourceNameUTF8 != nullptr)
        while (*resourceNameUTF8 != 0)
            hash = 31 * hash + (unsigned int) *resourceNameUTF8++;

    switch (hash)
    {
        case 0x6e514ac7:  numBytes = 179; return LastSession_json;
        default: break;
    }

    numBytes = 0;
    return nullptr;
}

const char* namedResourceList[] =
{
    "LastSession_json"
};

const char* originalFilenames[] =
{
    "LastSession.json"
};

const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8);
const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8)
{
    for (unsigned int i = 0; i < (sizeof (namedResourceList) / sizeof (namedResourceList[0])); ++i)
        if (strcmp (namedResourceList[i], resourceNameUTF8) == 0)
            return originalFilenames[i];

    return nullptr;
}

}
