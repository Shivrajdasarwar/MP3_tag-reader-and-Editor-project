/* Name: Dasarwar Shivraj
   Project: mp3 tag reader and editor
   Date: 07/08/2025
*/

#include <stdio.h>
#include <string.h>
#include "mp3_tag.h"

// 🆘 ============================= HELP MENU FUNCTION ============================== 🆘
void display_help_menu()
{
    printf("\n📘 ========================== MP3 TAG TOOL HELP ========================== 📘\n");
    printf("📌 Please Follow the Procedure :\n");
    printf("🔎 For Viewing      : ./a.out -v <.mp3 file>\n");
    printf("📝 For Editing      : ./a.out -e -t/-a/-A/-m/-y/-c <changing_text> <.mp3 file>\n");
    printf("🆘 For Getting Help : ./a.out --help\n");
    printf("==========================================================================\n\n");
}

// 👀 ========================== VIEW MP3 TAGS FUNCTION ============================ 👀
Status view_the_mp3_file(Mp3FileInfo *mp3)
{
    // 📋 Array of tag labels to display
    char *labels[6] = {
        "🎵 Title       : ",
        "🎤 Artist Name : ",
        "💽 Album       : ",
        "📅 Year        : ",
        "🎧 Genre       : ",
        "💬 Comments    : "
    };

    char tag[5] = {0};                     // 🏷️ To store 4-character frame ID (e.g., "TIT2")
    unsigned char size_bytes[4];          // 🔢 Raw size bytes from the tag
    int i;

    rewind(mp3->file_ptr);                // 🔁 Go to beginning of file
    fseek(mp3->file_ptr, 10, SEEK_SET);   // ⏩ Skip 10-byte ID3v2 header

    // 🔁 Loop through 6 standard ID3v2 frames
    for (i = 0; i < 6; i++)
    {
        // 🏷️ Read 4-character tag name
        fread(tag, 1, 4, mp3->file_ptr);
        tag[4] = '\0';  // 🚫 Null terminate

        // 🔢 Read the next 4 bytes representing frame size
        fread(size_bytes, 1, 4, mp3->file_ptr);

        // 🔄 Convert from sync-safe big endian format to integer
        int size = big_endian_to_little_endian(size_bytes);

        // ⏩ Skip 3 bytes of flags
        fseek(mp3->file_ptr, 3, SEEK_CUR);

        // 📥 Read the actual tag data into a buffer
        char buffer[size];
        fread(buffer, 1, size - 1, mp3->file_ptr);  // -1 to skip encoding byte

        // 🖨️ Print label
        printf("%s", labels[i]);

        // 🖨️ Print frame content
        for (int j = 0; j < size - 1; j++)
        {
            printf("%c", buffer[j]);
        }
        printf("\n");
    }

    printf("\n✅ Tag Reading Complete!\n");
    return success;
}

// 🔁 ================= BIG-ENDIAN TO LITTLE-ENDIAN CONVERSION ================= 🔁
unsigned int big_endian_to_little_endian(unsigned char *size_bytes)
{
    // 📦 Convert 4 sync-safe bytes to actual integer (used by ID3v2 size encoding)
    return (size_bytes[0] << 21) | 
           (size_bytes[1] << 14) | 
           (size_bytes[2] << 7)  | 
           (size_bytes[3]);  
}
