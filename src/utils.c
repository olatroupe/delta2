#include "utils.h"
#include <omega/display.h>
int get_string_length(char *string)
{
    for(int i=0;i<100;i++)
    {
        if(string[i] == '\0')
        {
            return i+1;
        }
    }
    return -1;
}
void print_center(char *message, int y)
{
    dprintf(198-((get_string_length(message)/2)*8),y,C_WHITE,"%s",message);
}
void print_message(int minutes, int seconds, int time, char *message, int actual_minutes, int actual_seconds)
{

	if(actual_minutes == minutes && actual_seconds >=seconds && actual_seconds <=seconds + time)
	{
        print_center(message,112);
	}

}