/**
 * @file kwt_comm.c
 * @brief common interfaces
 * @version 0.1
 * @date 2022-09-06
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#include "comm_def.h"
#include "comm_func.h"
#include "comm_error_code.h"

/**
 * @description: parse string of buffer
 * @param [in] str  string of buffer
 * @param [in] key  key
 * @param [out] value  value of key
 * @return 0 success, else failure
 */
INT_X KWT_COMM_ParseStr(char *str, char *key, int *value)
{
    int i, j = 0;
    int len = 0;
    char tmpStr[32] = {0};
    char strValue[32] = {0};

    len = strlen(str);
    for(i = 0; i < len; i++)
    {
        if('\"' == str[i])
        {
            for(j = 0; str[++i] != '\"'; j++)
            {
                tmpStr[j] = str[i];
            }

            tmpStr[j] = '\0';
            j = 0;
            if(!strcmp(tmpStr, key))
            {
                for(j = 0; str[i++] != ':'; j++);

                for(j = 0; str[i] != ','; j++)
                {
                    if('}'== str[i+1] && '}'== str[i+2])
                    {
                        strValue[j] = str[i++];
                        j++;
                        break;
                    }
                    strValue[j] = str[i++];
                } 
                
                strValue[j] = '\0';
                *value = atoi(strValue);
                return 0;
            }
        }

    }
    printf("%s:[%d]Not found [%s] value !\n",__FUNCTION__, __LINE__, key);
    return -1;
}
