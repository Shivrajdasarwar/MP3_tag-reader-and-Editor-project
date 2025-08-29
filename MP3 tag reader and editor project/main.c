/* Name: Dasarwar Shivraj
   Project: mp3 tag reader and editor
   Date: 07/08/2025
*/

#include <stdio.h>
#include "mp3_tag.h"

int main(int argc, char *argv[])
{
    // Check for minimum number of arguments
    if (argc < 2)
    {
        printf("\n🚫 ============================ ERROR ============================= 🚫\n");
        printf("❌ Error                                 : Invalid Number of Arguments\n");
        printf("📌 Please Follow the Procedure           :\n");
        printf("📘 Usage                                 :\n");
        printf("🔎 For Viewing                           : ./a.out -v <.mp3 file>\n");
        printf("📝 For Editing                           : ./a.out -e -t/-a/-A/-m/-y/-c <new_text> <.mp3 file>\n");
        printf("🆘 For Help                              : ./a.out --help\n");
        printf("====================================================================\n");
        return 0;
    }

    // Initialize MP3 file structure
    Mp3FileInfo mp3;
    mp3.file_ptr         = NULL;
    mp3.new_file_name    = NULL;

    // 🔍 Determine the operation type
    OperationType result = check_operation(argv);

    // If operation is View
    if (result == Operation_View)
    {
        if (read_and_validate_view_args(argv, &mp3) == failure)
        {   
            return failure;
        }

        open_file(&mp3);

        if (view_the_mp3_file(&mp3) == failure)
        {
            return failure;
        }
    }

    // If operation is Edit
    else if (result == Operation_Edit)
    {
        if (read_and_validate_edit_args(argv, &mp3) == failure)
        {
            return failure;
        }

        open_file_for_edit(&mp3);
        copy_first_part(&mp3);

        // Replace original file with the edited one
        printf("\n📂 Renamed new file to original file name\n");
        remove(mp3.file_name);
        rename(mp3.new_file_name, mp3.file_name);
    }

    // If help option selected
    else if (result == Operation_Help)
    {
        display_help_menu();
    }

    //Invalid operation
    else
    {
        printf("\n⚠️  ======================= INVALID OPERATION TYPE ======================== ⚠️\n");
        printf("❌ Error                                 : Invalid Operation Type\n");
        printf("📌 Please Follow the Procedure           :\n");
        printf("📘 Usage                                 :\n");
        printf("🔎 For Viewing                           : ./a.out -v <.mp3 file>\n");
        printf("📝 For Editing                           : ./a.out -e -t/-a/-A/-m/-y/-c <new_text> <.mp3 file>\n");
        printf("🆘 For Help                              : ./a.out --help\n");
        printf("=============================================================================\n");
    }

    return 0;
}
