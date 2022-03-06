/* namnh_ch.c

   +-------------------------------------------+
   |   Copyright (C) 1995 by Lance W. Latham.  |
   |         All rights reserved.              |
   +-------------------------------------------+
   
   Routine in the Chinese calendar series to return the name of a 
   'nien hao', or regnal period, given the standard indices for 
   dynasty, emperor and 'nien hao'.
   
   INPUTS:
   1. d, type int, the standard SCDTL dynasty index. Valid values
      are 1 - 35.
   2. e, type int, the standard SCDTL emperor index. Valid values
      depend upon the dynasty, and are returned by the routine in
      this series, 'emperors_for_dynasty ()'.
   3. n, type int, the standard SCDTL 'nien hao' index. Valid values
      depend upon the dynasty and emperor, and are returned by the
      routine in this series, 'nien_hao_for_emperor ()'.
   
   OUTPUTS:
   1. Returned by routine, string, the name of the 'nien hao' for 
      the given dynasty, emperor and 'nien hao'.
      
   NOTES:
   1. The 'nien hao' were not used before the Western Han dynasty (dynasty
      index 12), and were not used by the first 3 emperors of that dynasty.
      The 'nien hao' tradition was abolished by the Republic. The name 
      of 'nien hao' is assigned a value of 'NONE' for those periods when 
      the tradition was not observed.
      
   2. The 'nien hao' were used to distinguish groups of years as having a
      certain character as a period. In some cases, the 'nien hao' is 
      applied to only one year, in other cases to many years. In some 
      cases, an emperor distinguished many 'nien hao' during his reign,
      while in other cases, the entire reign was associated with a single
      'nien hao'. During the final dynasties, the tradition was to 
      associate a single 'nien hao' with the entire period of the reign.
      
   3. All 'nien hao' were named. 
   
   4. The name of a given 'nien hao' is simply a matter of historical 
      record. This routine simply performs a table look-up for the 
      appropriate indices to return a string. There are no tricks 
      in this routine. The method is not 'efficient' from the 
      standpoint of execution. The technique was chosen to make 
      maintenance as simple as possible, since user changes and 
      additions are more likely for this calendar.
      
   5. This routine returns the following values for various input
      situations:
      5.1. NULL, for invalid values of dynasty, emperor and 'nien hao'
           index.
      5.2. "NONE", for time periods when the 'nien hao' tradition
          was not observed.
      5.3. "X", to indicate an internal error resulting from the
          designation of a combination of indices which point to
          a table entry which contains no 'nien hao'.
      5.4. "FALL-THRU ERROR", to indicate an internal error resulting
          from the failure of the routine to process a combination
          of input indices.   
      
   6. An area assigned to receive the output of this routine should 
      be large enough to contain the longest string which can be 
      returned, which is 22 characters, including the terminating null.
*/

#include <stdio.h>
#include "china_2.h"

char *name_of_nien_hao (int d, int e, int n)
{
   char *n0 = "NONE";
   char *n2 = "FALL-THRU ERROR";
   char *tab12_4 [2] = {"Ch'ien", "Hou"};
   char *tab12_5 [3] = {"Ch'ien", "Chung", "Hou"};
   char *tab12_6 [11] = {"Chien-yuan", "Yuan-kuang", "Yuan-so", 
                         "Yuan-shou", "Yuan-ting", "Yuan-feng", 
                         "T'ai-ch'u", "T'ien-han", "T'ai-shih", 
                         "Cheng-ho", "Hou-yuan"};
   char *tab12_7 [3] = {"Shih-yuan", "Yuan-feng", "Yuan-p'ing"};
   char *tab12_8 [7] = {"Pen-shih", "Ti-chieh", "Yuan-k'ang", 
                         "Shen-chueh", "Wu-feng", "Kan-lu", "Huang-lung"};
   char *tab12_9 [4] = {"Ch'u-yuan", "Yung-kuang", "Chien-chao", 
                        "Ching-ning"};
   char *tab12_10 [7] = {"Chien-shih", "Ho-p'ing", "Yang-so", 
                       "Hung-chia", "Yung-shih", "Yuan-yen", "Sui-ho"};
   char *tab12_11 [2] = {"Chien-p'ing", "Yuan-shou"};
   char *tab12_13 [2] = {"Chu-she", "Ch'u-shih"};
   char *tab13 [3] = {"Shih-chien-kuo", "T'ien-feng", "Ti-huang"};
   char *tab14 [12] [7] = 
        {{"Chien-wu", "Chien-wu Chung-yuan",  "X", "X", "X", "X", "X"}, 
        {"Yung-p'ing", "X",  "X", "X", "X", "X", "X"},
        { "Chien-ch'u", "Yuan-ho",  "Chang-ho", "X", "X", "X", "X"}, 
        {"Yung-yuan", "Yuan-hsing",  "X", "X", "X", "X", "X"},
        { "Yen-p'ing", "X",  "X", "X", "X", "X", "X"}, 
        { "Yung-ch'u", "Yuan-ch'u",  "Yung-ning", 
          "Chien-kuang", "Yen-kuang", "X", "X"},
        { "Yung-chien", "Yang-chia",  "Yung-ho", 
          "Han-an", "Chien-k'ang", "X", "X"}, 
        { "Yung-chia", "X",  "X", "X", "X", "X", "X"},
        { "Pen-ch'u", "X",  "X", "X", "X", "X", "X"}, 
        { "Chien-ho", "Ho-p'ing",  "Yuan-chia", "Yung-hsing", 
          "Yung-shou", "Yen-hsi", "Yung-k'ang"},
        { "Chien-ning", "Hsi-p'ing",  "Kuang-ho", 
          "Chung-p'ing", "X", "X", "X"}, 
        { "Ch'u-p'ing", "Hsing-p'ing", "Chien-an", "X", "X", "X", "X"}};
        
   char *tab15 [4] = {"Chien-hsing", "Yen-hsi", "Ching-yao", "Yen-hsing"};
   
   char *tab17 [4] [7] = {{"T'ai-shih", "Hsien-ning", "T'ai-k'ang", 
                          "X", "X", "X", "X"},
                          { "Yung-hsi", "Yuan-k'ang",  "Yung-k'ang", 
                          "Yung-ning", "T'ai-an", "Yung-hsing", "Kuang-hsi"},
                          { "Yung-chia", "X",  "X", "X", "X", "X", "X"},
                          { "Chien-hsing", "X",  "X", "X", "X", "X", "X"}};
                        
   char *tab18 [11] [3] = {{ "Chien-wu",  "T'ai-hsing",  "Yung-ch'ang"}, 
                           { "T'ai-ning",  "X",  "X"}, 
                           { "Hsien-ho",  "Hsien-k'ang",  "X"},
                           { "Chien-yuan",  "X",  "X"}, 
                           {"Yung-ho",  "Sh'eng-p'ing",  "X"}, 
                           { "Lung-ho",  "Hsing-ning",  "X"},
                           { "T'ai-ho",  "X",  "X"}, 
                           { "Hsien-an",  "X",  "X"}, 
                           { "Ning-k'ang", "T'ai-yuan",  "X"},
                           { "Lung-an",  "Yuan-hsing", "Yi-hsi"}, 
                           { "Yuan-hsi",  "X",  "X"}};
                         
   char *tab19 [7] [2] = {{"Yung-ch'u", "X"}, {"Ching-p'ing", "X"}, 
                          {"Yuan-chia", "X"}, {"Hsiao-chien", "Ta-ming"}, 
                          {"T'ai-shih", "T'ai-yu"}, {"Yuan-hui", "X"}, 
                          {"Sheng-ming", "X"}};
                        
   char *tab20 [5] [2] = {{"Chien-yuan", "X"}, {"Yung-ming", "X"}, 
                          {"Chien-wu", "Yung-t'ai"}, 
                          {"Yung-yuan", "X"}, {"Chung-hsing", "X"}};
   
   char *tab21_1 [7] = {"T'ien-chien", "P'u-t'ung", "Ta-t'ung", 
                        "Chung-ta-t'ung", "Ta-t'ung", "Chung-ta-t'ung", 
                        "T'ai-ch'ing"};
   
   char *tab21_24 [4] [2] = {{"X", "X"}, {"Ta-pao", "X"}, 
                             {"Ch'eng-sheng", "X"}, 
                             {"Shao-t'ai", "T'ai-p'ing"}};
   
   char *tab22 [5] [2] = {{"Yung-ting", "X"}, 
                          {"T'ien-chia", "T'ien-k'ang"}, 
                          {"Kuang-ta", "X"}, 
                          {"T'ai-chien", "X"}, 
                          {"Chih-te", "Cheng-ming"}};
   
   char *tab23 [3] [2] = {{"K'ai-hunag", "Jen-shou"}, 
                          {"Ta-yeh", "X"}, 
                          {"Yi-ning", "X"}};
   
   char *tab24_3 [14] = {"Yung-hui", "Hsien-ch'ing", "Lung-so", 
                         "Lin-te", "Ch'ien-feng", "Tsung-chang", 
                         "Hsien-heng", "Shang-yuan", "Yi-feng", 
                         "T'iao-lu", "Yung-lung", "K'ai-yueh", 
                         "Yung-ch'un", "Hung-tao"};
                         
   char *tab24_6 [10] = {"Tsai-ch'u", "T'ien-shou", "Ch'ang-shou", 
                         "Yen-tsai", "T'ien-ts'e-wan-sui", 
                         "Wan-sui-t'ung-t'ien", "Shen-kung", 
                         "Sheng-li", "Chiu-shih", "Ch'ang-an"};
                         
   char *tab24_7 [2] = {"Shen-lung", "Ching-lung"};
   
   char *tab24_9 [3] = {"Hsien-t'ien", "K'ai-yuan", "T'ien-pao"};
   
   char *tab24_10 [4] = {"Chih-te", "Ch'ien-yuan", 
                         "Shang-yuan", "Pao-ying"};
                         
   char *tab24_11 [3] = {"Kuang-te", "Yung-t'ai", "Ta-li"};
   
   char *tab24_12 [3] = {"Chien-chung", "Hsing-yuan", "Cheng-yuan"};
   
   char *tab24_17 [2] = {"T'ai-ho", "K'ai-ch'eng"};
   
   char *tab24_21 [5] = {"Chien-fu", "Kuang-ming", "Chung-ho", 
                         "Kuang-ch'i", "Wen-te"};
   
   char *tab24_22 [6] = {"Lung-chi", "Ta-shun", "Ching-fu", 
                         "Ch'ien-ning", "Kuang-hua", "T'ien-fu"};
   
   char *tab24_single [23] = {"Wu-te", "Cheng-kuan", "X", 
                              "Ssu-sheng", "Ch'ui-kung", "X", "X", 
                               "Ching-yun", "X", "X", "X", "X", 
                               "Yung-cheng", "Yuan-ho", 
                               "Ch'ang-ch'ing", "Pao-li", "X", 
                               "Hui-ch'ang", "Ta-chung", "Hsien-t'ung", 
                               "X", "X", "T'ien-yu"};
                            
   char *tab25 [2] [3] = {{"K'ai-p'ing", "Ch'ien-hua", "X"}, 
                          {"Ch'ien-hua", "Cheng-ming", "Lung-te"}};
   
   char *tab26 [4] [2] = {{"T'ung-kuang", "X"}, 
                          {"T'ien-ch'eng", "Ch'ang-hsing"}, 
                          {"Ying-shun", "X"}, {"Ch'ing-t'ai", "X"}};
   
   char *tab27 [2] [2] = {{"T'ien-fu", "X"}, {"T'ien-fu", "K'ai-yun"}};
   
   char *tab28 [2] [2] = {{"T'ien-fu", "Ch'ien-yu"}, {"Ch'ien-yu", "X"}};
   
   char *tab29 [2] = {"Kuang-shun", "Hsien-te"};
   
   char *tab30 [9] [9] = {{"Chien-lung", "Ch'ien-te", "K'ai-pao", 
                           "X", "X", "X", "X", "X", "X"},
                          {"T'ia-p'ing-hsing-kuo", "Yung-hsi", 
                           "Tuan-kung", "Ch'un-hua", "Chih-tao", 
                           "X", "X", "X", "X"},
                          {"Hsien-p'ing", "Ching-te", "Ta-chung-hsien-fu", 
                           "T'ien-hsi", "Ch'ien-hsing", "X", "X", "X", "X"},
                          {"T'ien-sheng", "Ming-tao", "Ching-yu", 
                           "Pao-yuan", "K'ang-ting", "Ch'ing-li", 
                           "Huang-yu", "Chih-ho", "Chia-yu"},
                          {"Chih-p'ing", "X", "X", "X", "X", 
                          "X", "X", "X", "X"},
                          {"Hsi-ning", "Yuan-feng", 
                           "X", "X", "X", "X", "X", "X", "X"},
                          {"Yuan-yu", "Shao-sheng", "Yuan-fu", 
                           "X", "X", "X", "X", "X", "X"},
                          {"Chien-chung-tsing-kuo", "Ch'ung-ning", 
                           "Ta-kuan", "Cheng-ho", "Ch'ung-ho", 
                           "Hsuan-ho", "X", "X", "X"},
                          {"Ching-k'ang", "X", "X", "X", "X", "X", 
                          "X", "X", "X"}};
                        
   char *tab31 [9] [8] = {{"Chien-yen", "Shao-hsing", 
                           "X", "X", "X", "X", "X", "X"},
                        {"Lung-hsing", "Ch'ien-tao", "Ch'un-hsi", 
                          "X", "X", "X", "X", "X"},
                        {"Shao-hsi", "X", "X", "X", "X", "X", "X", "X"},
                        {"Ch'ing-yuan", "Chia-t'ai", "K'ai-hsi", 
                         "Chia-ting", "X", "X", "X", "X"},
                        {"Pao-ch'ing", "Shao-ting", "Tuan-p'ing", 
                         "Chia-hsi", "Ch'un-yu", "Pao-yu", "K'ai-ch'ing", 
                         "Ching-ting"},
                        {"Hsien-ch'un", "X", "X", "X", "X", "X", "X", "X"},
                        {"Te-yu", "X", "X", "X", "X", "X", "X", "X"},
                        {"Ching-yen", "X", "X", "X", "X", "X", "X", "X"},
                        {"Hsiang-hsing", "X", "X", "X", "X", 
                        "X", "X", "X"}};
                        
   char *tab32 [9] [3] = {{"Chih-yuan", "X", "X"}, 
                          {"Yuan-cheng", "Ta-te", "X"}, 
                          {"Chih-ta", "X", "X"},
                          {"Huang-ch'ing", "Yen-yu", "X"}, 
                          {"Chih-chih", "X", "X"}, 
                          {"T'ai-ting", "X", "X"},
                          {"T'ien-li", "X", "X"}, 
                          {"Chih-shun", "X", "X"}, 
                          {"Yuan-t'ung", "Chih-yuan", "Chih-cheng"}};
                        
   char *tab33 [19] ={"Hung-wu", "Chien-wen", "Yung-lo", "Hung-hsi", 
                      "Hsuan-te", "Cheng-t'ung", "Ching-t'ai", 
                      "T'ien-shun", "Ch'eng-hua", "Hung-chih", 
                      "Cheng-te", "Chia-tsing", "Lung-ch'ing", 
                      "Wan-li", "T'ai-ch'ang", "T'ien-ch'i", 
                      "Ch'ung-cheng", "Lung-wu", "Yung-li"};
                    
   char *tab34 [9] = {"K'ang-hsi", "Yung-cheng", "Ch'ien-lung", 
                      "Chia-ch'ing", "Tao-kuang", "Hsien-feng", 
                      "T'ung-chih", "Kuang-hsi", "Hsuan-t'ung"};
                        
                        
   if ((d < 1) || (d > 35))
      return (NULL);
      
   if ((e < 1) || (e > emperors_for_dynasty (d)))
      return (NULL);
      
   if ((n < 0) || (n > nien_hao_for_emperor (d, e)))
      return (NULL);
      
   if ((d > 0) && (d < 12))
      return (n0);

   if ((d == 12) && (e < 4))
      return (n0);

   if ((d == 12) && (e == 4))
      return (tab12_4 [n - 1]);
      
   if ((d == 12) && (e == 5))
      return (tab12_5 [n - 1]);   
 
   if ((d == 12) && (e == 6))
      return (tab12_6 [n - 1]);
      
   if ((d == 12) && (e == 7))
      return (tab12_7 [n - 1]);   
      
   if ((d == 12) && (e == 8))
      return (tab12_8 [n - 1]);   
      
   if ((d == 12) && (e == 9))
      return (tab12_9 [n - 1]);
      
   if ((d == 12) && (e == 10))
      return (tab12_10 [n - 1]);   
      
   if ((d == 12) && (e == 11))
      return (tab12_11 [n - 1]);   
 
   if ((d == 12) && (e == 12))
      return ("Yuan-shih");
 
   if ((d == 12) && (e == 13))
      return (tab12_13 [n - 1]);
 
   if ((d == 12) && (e == 14))
      return ("Keng-shih");
      
   if (d == 13)
      return (tab13 [n - 1]);
      
   if (d == 14)
      return (tab14 [e - 1] [n - 1]);
      
   if ((d == 15) && (e == 1))            
      return ("Chang-wu");
      
   if ((d == 15) && (e == 2))
      return (tab15 [n - 1]);
      
   if (d == 16)
      return ("Hsien-hsi");
      
   if (d == 17)
      return (tab17 [e - 1] [n - 1]);
      
   if (d == 18)
      return (tab18 [e - 1] [n - 1]);   
      
   if (d == 19)
      return (tab19 [e - 1] [n - 1]);   
               
   if (d == 20)
      return (tab20 [e - 1] [n - 1]);
 
   if ((d == 21) && (e == 1))
      return (tab21_1 [n - 1]);
 
   if ((d == 21) && (e > 1))
      return (tab21_24 [e - 1] [n - 1]);
      
   if (d == 22)
      return (tab22 [e - 1] [n - 1]);
      
   if (d == 23)
      return (tab23 [e - 1] [n - 1]);
      
   if ((d == 24) && (e == 3))
      return (tab24_3 [n - 1]);
   
   if ((d == 24) && (e == 6))
      return (tab24_6 [n - 1]);
   
   if ((d == 24) && (e == 7))
      return (tab24_7 [n - 1]);
   
   if ((d == 24) && (e == 9))
      return (tab24_9 [n - 1]);
   
   if ((d == 24) && (e == 10))
      return (tab24_10 [n - 1]);            
      
   if ((d == 24) && (e == 11))
      return (tab24_11 [n - 1]);   
      
   if ((d == 24) && (e == 12))
      return (tab24_12 [n - 1]);
      
   if ((d == 24) && (e == 17))
      return (tab24_17 [n - 1]);   
      
   if ((d == 24) && (e == 21))
      return (tab24_21 [n - 1]);   
      
   if ((d == 24) && (e == 22))
      return (tab24_22 [n - 1]);   
      
   if (d == 24)
      return (tab24_single [e - 1]);
 
   if (d == 25)
      return (tab25 [e - 1] [n - 1]);
      
   if (d == 26)
      return (tab26 [e - 1] [n - 1]);   
      
   if (d == 27)
      return (tab27 [e - 1] [n - 1]);   
      
   if (d == 28)
      return (tab28 [e - 1] [n - 1]);   
      
   if (d == 29)
      return (tab29 [e - 1]);
      
   if (d == 30)
      return (tab30 [e - 1] [n - 1]);   
      
   if (d == 31)
      return (tab31 [e - 1] [n - 1]);  
 
   if (d == 32)
      return (tab32 [e - 1] [n - 1]);
 
   if (d == 33)
      return (tab33 [e - 1]);
 
   if (d == 34)
      return (tab34 [e - 1]);
      
   if (d == 35)
      return (n0);
      
   return (n2);   
}
