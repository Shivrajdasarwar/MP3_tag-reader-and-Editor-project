/* Name: Dasarwar Shivraj
   Project: mp3 tag reader and editor
   Date: 07/08/2025
*/

#include <stdio.h>
#include <string.h>
#include "mp3_tag.h"

Status open_file(Mp3FileInfo *mp3)
{
    // 📂 Try opening the file in read mode
    mp3->file_ptr = fopen(mp3->file_name, "r");

    // 🔍 Check if the file was opened successfully
    if (mp3->file_ptr == NULL)
    {
        printf("\n🚫 ======================= FILE OPEN ERROR ======================= 🚫\n");
        perror("❌ fopen");
        fprintf(stderr, "📛 Error                          : Failed to open the MP3 file\n");
        printf("📄 File Name                      : %s\n", mp3->file_name);
        printf("====================================================================\n");
        return failure;
    }
    else
    {
        printf("\n✅ ======================== FILE OPENED ========================== ✅\n");
        printf("📄 File opened successfully       : %s\n", mp3->file_name);
        printf("====================================================================\n");
    }

    return success;
}
