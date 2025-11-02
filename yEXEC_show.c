/*============================[[    beg-code    ]]============================*/
#include   "yEXEC.h"
#include   "yEXEC_priv.h"



/*====================------------------------------------====================*/
/*===----                      date handling                           ----===*/
/*====================------------------------------------====================*/
static void      o___DATES___________________o (void) {;}

char*  yEXEC_dur   (ullong a_dur, char c_fmt)                { return yexec_uage (a_dur + 1  , 1      , c_fmt); }
char*  yEXEC_age   (ullong a_epoch, char c_fmt)              { return yexec_uage (time (NULL), a_epoch, c_fmt); }
char*  yEXEC_ager  (ullong a_beg, ullong a_end, char c_fmt)  { return yexec_uage (a_beg      , a_end  , c_fmt); }

char
yEXEC_unage             (char a_age [LEN_SHORT], ullong *r_age)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        x_age       [LEN_SHORT] = "";
   int         l           =    0;
   char        x_unit      =  '-';
   ullong      x_multi     =    0;
   ullong      x_num       =    0;
   /*---(header)-------------------------*/
   DEBUG_YEXEC  yLOG_senter  (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_age  != NULL)  *r_age  = 0;
   /*---(defense)------------------------*/
   --rce;  if (a_age == NULL) {
      return rce;
   }
   ystrlcpy (x_age, a_age, LEN_SHORT);
   l = strlen (x_age);
   --rce;  if (l  < 2) {
      DEBUG_YEXEC  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (l  > 3) {
      DEBUG_YEXEC  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(multiplier)---------------------*/
   x_unit = x_age [l - 1];
   DEBUG_YEXEC  yLOG_schar   (x_unit);
   --rce;  switch (x_unit) {
   case  's' : x_multi = 1;                         break;
   case  'm' : x_multi = 60;                        break;
   case  'h' : x_multi = 60 * 60;                   break;
   case  'd' : x_multi = 60 * 60 * 24;              break;
   case  'M' : case  'o' : x_multi = 60 * 60 * 24 * 30;         break;
   case  'Y' : case  'y' : x_multi = 60 * 60 * 24 * 365;        break;
   case  'C' : case  'c' : x_multi = 60 * 60 * 24 * 365 * 100;  break;
   case  'ê' : x_multi = 60 * 60 * 24 * 365 * 100 * 100;  break;
   case  'ò' : x_multi = 60 * 60 * 24 * 365 * 100 * 100 * 100;  break;
   default   :
               DEBUG_YEXEC  yLOG_snote   ("unknown unit");
               DEBUG_YEXEC  yLOG_sexitr  (__FUNCTION__, rce);
               return rce;
   }
   DEBUG_YEXEC  yLOG_sint    (x_multi);
   /*---(clean value)--------------------*/
   x_age [l - 1] = '\0';
   if  (x_age [0] == '·')  x_age [0] = ' ';
   if  (x_age [1] == '·')  x_age [1] = ' ';
   DEBUG_YEXEC  yLOG_snote   (x_age);
   /*---(get value)----------------------*/
   if      (l == 2 && x_age [0] == '<')  x_num = 0;
   else if (l == 3 && x_age [1] == '<')  x_num = 0;
   else                                  x_num = atoi (x_age);
   --rce;  if (x_num == 0 && strcmp (x_age, "0") != 0) {
      DEBUG_YEXEC  yLOG_snote   ("count not understand value");
      DEBUG_YEXEC  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YEXEC  yLOG_sint    (x_num);
   /*---(final value)--------------------*/
   x_num *= x_multi;
   DEBUG_YEXEC  yLOG_sint    (x_num);
   /*---(save-back)----------------------*/
   if (r_age  != NULL)  *r_age  = x_num;
   /*---(complete)-----------------------*/
   DEBUG_YEXEC  yLOG_sexit   (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      size handling                           ----===*/
/*====================------------------------------------====================*/
static void      o___SIZES___________________o (void) {;}

char*  yEXEC_size  (ullong a_size, char c_fmt)  { return yexec_usize (a_size, c_fmt); }

