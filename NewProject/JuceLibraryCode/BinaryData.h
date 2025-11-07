/* =========================================================================================

   This is an auto-generated file: Any edits you make may be overwritten!

*/

#pragma once

namespace BinaryData
{
    extern const char*   ABloop_png;
    const int            ABloop_pngSize = 2508;

    extern const char*   arrowleft_png;
    const int            arrowleft_pngSize = 527;

    extern const char*   arrowright_png;
    const int            arrowright_pngSize = 547;

    extern const char*   bookmarkplus_png;
    const int            bookmarkplus_pngSize = 1011;

    extern const char*   bookmarkx_png;
    const int            bookmarkx_pngSize = 1080;

    extern const char*   brushcleaning_png;
    const int            brushcleaning_pngSize = 1473;

    extern const char*   fastbackward_png;
    const int            fastbackward_pngSize = 1598;

    extern const char*   fastforward_png;
    const int            fastforward_pngSize = 1075;

    extern const char*   fileplus_png;
    const int            fileplus_pngSize = 1089;

    extern const char*   listplus_png;
    const int            listplus_pngSize = 551;

    extern const char*   pause_png;
    const int            pause_pngSize = 532;

    extern const char*   play_png;
    const int            play_pngSize = 1442;

    extern const char*   repeat_png;
    const int            repeat_pngSize = 1155;

    extern const char*   skipback_png;
    const int            skipback_pngSize = 1228;

    extern const char*   skipforward_png;
    const int            skipforward_pngSize = 1138;

    extern const char*   split_png;
    const int            split_pngSize = 839;

    extern const char*   square_png;
    const int            square_pngSize = 608;

    extern const char*   trash2_png;
    const int            trash2_pngSize = 965;

    extern const char*   volume2_png;
    const int            volume2_pngSize = 1590;

    extern const char*   volumeoff_png;
    const int            volumeoff_pngSize = 1545;

    extern const char*   LastSession_json;
    const int            LastSession_jsonSize = 113;

    // Number of elements in the namedResourceList and originalFileNames arrays.
    const int namedResourceListSize = 21;

    // Points to the start of a list of resource names.
    extern const char* namedResourceList[];

    // Points to the start of a list of resource filenames.
    extern const char* originalFilenames[];

    // If you provide the name of one of the binary resource variables above, this function will
    // return the corresponding data and its size (or a null pointer if the name isn't found).
    const char* getNamedResource (const char* resourceNameUTF8, int& dataSizeInBytes);

    // If you provide the name of one of the binary resource variables above, this function will
    // return the corresponding original, non-mangled filename (or a null pointer if the name isn't found).
    const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8);
}
