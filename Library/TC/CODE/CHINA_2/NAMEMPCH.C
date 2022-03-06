/* namempch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Returns the name of a Chinese emperor, given the dynasty and emperor
   indices.

   INPUTS:
   1. dyn_index, type int, the standard dynasty index for the Chinese 
      calendar. Valid values are 1 through 35.
   2. emp_index, type int, the standard emperor index for the Chinese 
      calendar. Valid values are a function of the dynasty index.   
   OUTPUTS:
   1. Returned by routine, string, the name of the indicated emperor.
   NOTES:
   1. An output area assigned to receive the output of this routine
      must be large enough to contain the longest string which can
      be returned, which is 19 characters, including the terminating 
      null (dynasty index 11, emperor index 3).
   2. This routine returns names in ASCII, using a modified Wade-Giles
      romanization. No characters with orthographic marks are used.
   3. Early 'dynasty' names are 'clan' names.
   4. The Republic of China is treated as the 35th dynasty.
   5. Names within one dynasty which have identical representations 
      as ASCII characters are distinguished by appending a digit
      in parentheses.
   6. This routine returns NULL for invalid input index values. 
   7. This routine uses a simple table-lookup technique, to facilitate
      changes.
*/

#include <stdio.h>
#include "china_2.h"

char *name_of_emperor (int dyn_index, int emp_index)
{
   char *tab01 [1] = {"Huang Ti"};
   char *tab02 [1] = {"Shao-hao"};
   char *tab03 [1] = {"Chuan-hsu"};
   char *tab04 [2] = {"Ti K'u", "Ti Chih"};
   char *tab05 [1] = {"T'ang Ti Yao"};
   char *tab06 [1] = {"Yu Ti Shun"};
   char *tab07 [18] = {"Ta Yu", "Ch'i", "T'ai-k'ang", "Chung-k'ang",
                       "Hsiang", "Han-cho", "Shao-k'ang", "Chu", 
                       "Huai", "Mang", "Hsieh","Pu-chiang",
                       "Chiung", "Chin", "K'ung-chia", "Kao", "Fa", 
                       "Li-kuei"};
   char *tab08 [17] = {"Ch'eng T'ang", "T'ai-chia", "Wu-ting",
                       "T'ai-keng", "Hsiao-chia", "Yung-chi",
                       "T'ai-wu", "Chung-ting", "Wai-jen",     
                       "Chien-chia", "Tsu-yi", "Tsu-hsin",
                       "Ch'iang-chia", "Tsu-ting", "Nan-keng",
                       "Hu-chia", "P'an-keng"};
   char *tab09 [12] = {"P'an-keng", "Hsiao-hsin", "Hsiao-yi",
                       "Wu-ting", "Tsu-keng", "Tsu-chia",   
                       "Lin-hsin",   "K'ang-ting", "Wu-yi",
                       "Wen-wu-ting",  "Ti-yi", "Ti-hsin"};
   char *tab10 [35] = {"Wu Wang", "Ch'eng Wang", "K'ang Wang", 
                       "Chao Wang", "Mu Wang", "Kung Wang", 
                       "I Wang (1)", "Hsiao Wang", "I Wang (2)", 
                       "Li Wang", "Kung-ho", "Hsuan Wang", "Yu Wang",         
                       "P'ing Wang", "Huan Wang", "Chuang Wang",
                       "Hsi Wang", "Hui Wang", "Hsiang Wang", 
                       "Ch'ing Wang", "K'uang Wang", "Ting Wang", 
                       "Chien Wang", "Ling Wang", "Ching Wang (1)", 
                       "Ching Wang (2)", "Yuan Wang", 
                       "Cheng-ting Wang", "K'ao Wang",       
                       "Wei-lieh Wang", "An Wang", "Lieh Wang",       
                       "Hsien Wang", "Shen-ching Wang", "Nan Wang"};        
   char *tab11 [5] = {"Chao-hsiang Wang", "Hsiao-wen Wang",     
                      "Chuang-hsiang Wang", "Shih-huang Ti", "Erh-shih"};
   char *tab12 [14] = {"Kao Tsu", "Hui Ti", "Lu Hou", "Wen Ti",   
                       "Ching Ti", "Wu Ti", "Chao Ti", "Hsuan Ti", 
                       "Yuan Ti", "Ch'eng Ti", "Ai Ti", "P'ing Ti",
                       "Ju-tzu", "Huai-yang Wang"};
   char *tab13 [1] = {"Wang Mang"};
   char *tab14 [12] = {"Kuang-wu Ti", "Ming Ti", "Chang Ti",   
                       "Ho Ti", "Shang Ti", "An Ti", "Shun Ti",    
                       "Ch'ung Ti", "Chih Ti", "Huan Ti", "Ling Ti",    
                       "Hsien Ti"};   
   char *tab15 [2] = {"Chao-lieh Ti", "Hou Chu"};     
   char *tab16 [1] = {"Ch'en-liu Wang"};
   char *tab17 [4] = {"Wu Ti", "Hui Ti", "Huai Ti", "Min Ti"}; 
   char *tab18 [11] = {"Yuan Ti", "Ming Ti", "Ch'eng Ti", "K'ang Ti",    
                       "Mu Ti", "Ai Ti", "Fei Ti", "Chien-wen Ti",
                       "Hsiao-wu Ti", "An Ti", "Kung Ti"};     
   char *tab19 [7] = {"Wu Ti", "Fei Ti", "Wen Ti", "Hsiao-wu Ti",
                      "Ming Ti", "Fei Ti", "Shun Ti"};    
   char *tab20 [5] = {"Kao Ti", "Wu Ti", "Ming Ti", 
                      "Tung-hun Hou", "Ho Ti"};       
   char *tab21 [4] = {"Wu Ti", "Chien-wen Ti", "Yuan Ti", "Ching Ti"};    
   char *tab22 [5] = {"Wu Ti", "Wen Ti", "Fei Ti", "Hsuan Ti", "Hou Chu"}; 
   char *tab23 [3] = {"Wen Ti", "Yang Ti", "Kung Ti"};
   char *tab24 [23] = {"Kao Tsu", "T'ai Tsung", "Kao Tsung",     
                       "Chung Tsung", "Wu Hou", "Tse-t'ien Ti",
                       "Chung Tsung",  "Jui Tsung", "Hsuan Tsung", 
                       "Su Tsung", "Tai Tsung", "Te Tsung",     
                       "Shun Tsung", "Hsien Tsung", "Mu Tsung",     
                       "Ching Tsung", "Wen Tsung", "Wu Tsung",     
                       "Hsuan Tsung", "Yi Tsung", "Hsi Tsung",    
                       "Chao Tsung", "Chao-hsuan Ti"};
   char *tab25 [2] = {"T'ai Tsu", "Mo Ti"};   
   char *tab26 [4] = {"Chuang Tsung", "Ming Tsung", "Min Ti", "Fei Ti"};      
   char *tab27 [2] = {"Kao Tsu", "Ch'u Ti"};
   char *tab28 [2] = {"Kao Tsu", "Yin Ti"}; 
   char *tab29 [2] = {"T'ai Tsu", "Shih Tsung"};
   char *tab30 [9] = {"T'ai Tsu", "T'ai Tsung", "Chen Tsung", 
                      "Jen Tsung",  "Ying Tsung", "Shen Tsung", 
                      "Che Tsung", "Hui Tsung", "Ch'in Tsung"};
   char *tab31 [9] = {"Kao Tsung", "Hsiao Tsung", "Kuang Tsung",
                      "Ning Tsung", "Li Tsung", "Tu Tsung",   
                      "Kung Tsung", "Tuan Tsung", "Ti Ping"};    
   char *tab32 [9] = {"Shih Tsu", "Cheng Tsung", "Wu Tsung",    
                      "Jen Tsung", "Ying Tsung", "T'ai-ting Ti",
                      "Ming Tsung", "Wen Tsung", "Shun Ti"};     
   char *tab33 [19] = {"T'ai Tsu", "Hui Ti", "Ch'eng Tsu",     
                       "Jen Tsung", "Hsuan Tsung", "Ying Tsung",    
                       "Ching Ti", "Ying Tsung", "Hsien Tsung",   
                       "Hsiao Tsung", "Wu Tsung", "Shih Tsung",    
                       "Mu Tsung", "Shen Tsung", "Kuang Tsung",   
                       "Hsi Tsung", "Ssu Tsung", "Tang Wang",     
                       "Yung-ming Wang"};
   char *tab34 [9] = {"Sheng Tsu", "Shih Tsung", "Kao Tsung",  
                       "Jen Tsung", "Hsuan Tsung", "Wen Tsung",  
                       "Mu Tsung", "Te Tsung", "Mo Ti"};      
   char *tab35 [1] = {"NONE"};    

   if ((dyn_index < 1) || (dyn_index > 35))
      return (NULL);
      
   if (emp_index < 1)
      return (NULL);
      
   if (emp_index > emperors_for_dynasty (dyn_index))
      return (NULL);
      
   if (dyn_index == 1)
      return (tab01 [emp_index - 1]);
      
   if (dyn_index == 2)
      return (tab02 [emp_index - 1]);
      
   if (dyn_index == 3)
      return (tab03 [emp_index - 1]);
      
   if (dyn_index == 4)
      return (tab04 [emp_index - 1]);
      
   if (dyn_index == 5)
      return (tab05 [emp_index - 1]);
      
   if (dyn_index == 6)
      return (tab06 [emp_index - 1]);
      
   if (dyn_index == 7)
      return (tab07 [emp_index - 1]);
      
   if (dyn_index == 8)
      return (tab08 [emp_index - 1]);
      
   if (dyn_index == 9)
      return (tab09 [emp_index - 1]);
      
   if (dyn_index == 10)
      return (tab10 [emp_index - 1]);
      
   if (dyn_index == 11)
      return (tab11 [emp_index - 1]);
      
   if (dyn_index == 12)
      return (tab12 [emp_index - 1]);
      
   if (dyn_index == 13)
      return (tab13 [emp_index - 1]);
      
   if (dyn_index == 14)
      return (tab14 [emp_index - 1]);
      
   if (dyn_index == 15)
      return (tab15 [emp_index - 1]);
      
   if (dyn_index == 16)
      return (tab16 [emp_index - 1]);
      
   if (dyn_index == 17)
      return (tab17 [emp_index - 1]);
      
   if (dyn_index == 18)
      return (tab18 [emp_index - 1]);
      
   if (dyn_index == 19)
      return (tab19 [emp_index - 1]);
      
   if (dyn_index == 20)
      return (tab20 [emp_index - 1]);
      
   if (dyn_index == 21)
      return (tab21 [emp_index - 1]);
      
   if (dyn_index == 22)
      return (tab22 [emp_index - 1]);
      
   if (dyn_index == 23)
      return (tab23 [emp_index - 1]);
      
   if (dyn_index == 24)
      return (tab24 [emp_index - 1]);
      
   if (dyn_index == 25)
      return (tab25 [emp_index - 1]);
      
   if (dyn_index == 26)
      return (tab26 [emp_index - 1]);
      
   if (dyn_index == 27)
      return (tab27 [emp_index - 1]);
      
   if (dyn_index == 28)
      return (tab28 [emp_index - 1]);
      
   if (dyn_index == 29)
      return (tab29 [emp_index - 1]);
      
   if (dyn_index == 30)
      return (tab30 [emp_index - 1]);
      
   if (dyn_index == 31)
      return (tab31 [emp_index - 1]);
      
   if (dyn_index == 32)
      return (tab32 [emp_index - 1]);   
 
   if (dyn_index == 33)
      return (tab33 [emp_index - 1]);
      
   if (dyn_index == 34)
      return (tab34 [emp_index - 1]);
      
   if (dyn_index == 35)
      return (tab35 [emp_index - 1]); 
 
    return (NULL);
}
