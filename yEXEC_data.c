/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "yEXEC.h"
#include    "yEXEC_priv.h"
/*········´ ´·····················´ ´·········································*/



/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/
/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2011 1robert.s.heatherly at balsashrike at gmail dot com"

#define  P_LICENSE     \
   "the only place you could have gotten this code is my github, my website,¦"   \
   "or illegal sharing. given that, you should be aware that this is GPL licensed."

#define  P_COPYLEFT    \
   "the GPL COPYLEFT REQUIREMENT means any modifications or derivative works¦"   \
   "must be released under the same GPL license, i.e, must be free and open."

#define  P_INCLUDE     \
   "the GPL DOCUMENTATION REQUIREMENT means that you must include the original¦" \
   "copyright notice and the full licence text with any resulting anything."

#define  P_AS_IS       \
   "the GPL NO WARRANTY CLAUSE means the software is provided without any¦"      \
   "warranty and the author cannot be held liable for damages."

#define  P_THEFT       \
   "if you knowingly violate the spirit of these ideas, i suspect you might "    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/



/*====================------------------------------------====================*/
/*===----                    data on single process                    ----===*/
/*====================------------------------------------====================*/
static void      o___SINGLE__________________o (void) {;}

char
yexec_data__pubname     (int a_rpid, char a_unit, char r_public [LEN_TITLE])
{
   /*---(locals)-----------+-----+-----+-*/
   int         rce         =  -10;
   int         rc          =    0;
   char        x_file      [LEN_RECD]  = "";
   FILE       *f;
   char        x_recd      [LEN_RECD]  = "";
   int         l           =    0;
   char       *p           = NULL;
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_public != NULL)  ystrlcpy (r_public, "", LEN_TITLE);
   /*---(decide file)--------------------*/
   if (a_unit != 'y')  sprintf (x_file, "/proc/%d/comm", a_rpid);
   else                sprintf (x_file, "/tmp/%d_comm" , a_rpid);
   DEBUG_YEXEC   yLOG_info    ("x_file"    , x_file);
   /*---(open proc)----------------------*/
   f = fopen (x_file, "rt");
   DEBUG_YEXEC   yLOG_point   ("f"         , f);
   --rce;  if (f == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read line)---------------------*/
   p = fgets (x_recd, LEN_RECD, f);
   DEBUG_YEXEC   yLOG_point   ("read"      , p);
   /*---(close file)--------------------*/
   rc = fclose (f);
   DEBUG_YEXEC   yLOG_value   ("close"     , rc);
   --rce;  if (rc != 0 || p == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(parse data)--------------------*/
   l = strlen (x_recd);
   if (x_recd [l - 1] == '\n')  x_recd [--l] = '\0';
   DEBUG_YEXEC   yLOG_info    ("x_recd"    , x_recd);
   /*---(save-back)---------------------*/
   if (r_public != NULL)  ystrlcpy (r_public, x_recd, LEN_TITLE);
   /*---(complete)----------------------*/
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yexec_data__cmdline     (int a_rpid, char a_unit, char r_cmdline [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   int         rce         =  -10;
   int         rc          =    0;
   char        x_file      [LEN_RECD]  = "";
   FILE       *f;
   char        x_recd      [LEN_RECD]  = "";
   int         i           =    0;
   int         l           =    0;
   char       *p           = NULL;
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_cmdline != NULL)  ystrlcpy (r_cmdline, "", LEN_RECD);
   /*---(defense)-----------------------*/
   if (a_unit != 'y')  sprintf (x_file, "/proc/%d/cmdline", a_rpid);
   else                sprintf (x_file, "/tmp/%d_cmdline" , a_rpid);
   DEBUG_YEXEC   yLOG_info    ("x_file"    , x_file);
   /*---(open proc)----------------------*/
   f = fopen (x_file, "rt");
   DEBUG_YEXEC   yLOG_point   ("f"         , f);
   --rce;  if (f == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read line)---------------------*/
   p = fgets (x_recd, LEN_RECD, f);
   DEBUG_YEXEC   yLOG_point   ("read"      , p);
   /*---(close file)--------------------*/
   rc = fclose (f);
   DEBUG_YEXEC   yLOG_value   ("close"     , rc);
   --rce;  if (rc != 0 || p == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(parse data)--------------------*/
   while (1) {
      if (x_recd [i] == '\0' && x_recd [i + 1] == '\0')  break;
      if (x_recd [i] == '\0')  x_recd [i] = ' ';
      ++i;
   }
   l = strlen (x_recd);
   if (x_recd [l - 1] == '\n')  x_recd [--l] = '\0';
   DEBUG_YEXEC   yLOG_info    ("x_recd"    , x_recd);
   /*---(save-back)---------------------*/
   if (r_cmdline != NULL)  ystrlcpy (r_cmdline, x_recd, LEN_RECD);
   /*---(complete)----------------------*/
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yexec_data__env_var     (char a_env [LEN_HUGE], char a_var [LEN_TITLE], char r_str [LEN_PATH], long *r_val)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_var       [LEN_TITLE] = "";
   int         x_len       =    0;
   char       *p           =    0;
   char       *q           =    0;
   int         l           =    0;
   char        x_str       [LEN_PATH]  = "";
   long        x_val       =    0;
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_str    != NULL)  strcpy (r_str, "");
   if (r_val    != NULL)  *r_val    = 0;
   /*---(defense)-----------------------*/
   DEBUG_YEXEC   yLOG_point   ("a_env"     , a_env);
   --rce;  if (a_env == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YEXEC   yLOG_point   ("a_var"     , a_var);
   --rce;  if (a_var == NULL || a_var [0] == '\0') {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YEXEC   yLOG_info    ("a_var"     , a_var);
   /*---(prepare)-----------------------*/
   snprintf (x_var, LEN_TITLE, "%s=", a_var);
   DEBUG_YEXEC   yLOG_info    ("x_var"     , x_var);
   x_len = strlen (x_var);
   DEBUG_YEXEC   yLOG_value   ("x_len"     , x_len);
   /*---(find variable name)------------*/
   p = strstr (a_env, x_var);
   DEBUG_YEXEC   yLOG_point   ("p"         , p);
   if (p == NULL) {
      DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   DEBUG_YEXEC   yLOG_info    ("p"         , p);
   /*---(find trailing space)-----------*/
   q = strchr (p, ' ');
   DEBUG_YEXEC   yLOG_point   ("q"         , q);
   if (q == NULL) {
      DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(isolate)-----------------------*/
   l = q - p - x_len + 1;
   DEBUG_YEXEC   yLOG_value   ("l"         , l);
   ystrlcpy (x_str, p + x_len, l);
   DEBUG_YEXEC   yLOG_info    ("x_str"     , x_str);
   x_val    = atol (x_str);
   DEBUG_YEXEC   yLOG_value   ("x_val"     , x_val);
   /*---(save-back)---------------------*/
   if (r_str    != NULL)  ystrlcpy (r_str, x_str, LEN_PATH);
   if (r_val    != NULL)  *r_val    = x_val;
   /*---(complete)----------------------*/
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return 0;
}

/*> char                                                                              <* 
 *> yexec_data__windowid    (char a_env [LEN_HUGE], long *r_window)                   <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rce         =  -10;                                                <* 
 *>    char        rc          =    0;                                                <* 
 *>    char       *p           =    0;                                                <* 
 *>    char       *q           =    0;                                                <* 
 *>    int         l           =    0;                                                <* 
 *>    char        t           [LEN_LABEL] = "";                                      <* 
 *>    long        x_window    =    0;                                                <* 
 *>    /+---(default)-----------------------+/                                        <* 
 *>    if (r_window != NULL)  *r_window = 0;                                          <* 
 *>    /+---(find window)-------------------+/                                        <* 
 *>    p = strstr (x_recd, "WINDOWID=");                                              <* 
 *>    DEBUG_YEXEC   yLOG_point   ("p"         , p);                                  <* 
 *>    if (p == NULL) {                                                               <* 
 *>       DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);                                  <* 
 *>       return 0;                                                                   <* 
 *>    }                                                                              <* 
 *>    DEBUG_YEXEC   yLOG_info    ("p"         , p);                                  <* 
 *>    /+---(find space)--------------------+/                                        <* 
 *>    q = strchr (p, ' ');                                                           <* 
 *>    DEBUG_YEXEC   yLOG_point   ("q"         , q);                                  <* 
 *>    if (q == NULL) {                                                               <* 
 *>       DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);                                  <* 
 *>       return 0;                                                                   <* 
 *>    }                                                                              <* 
 *>    /+---(isolate)-----------------------+/                                        <* 
 *>    l = q - p - 8;                                                                 <* 
 *>    DEBUG_YEXEC   yLOG_value   ("l"         , l);                                  <* 
 *>    ystrlcpy (t, p + 9, l);                                                        <* 
 *>    DEBUG_YEXEC   yLOG_info    ("t"         , t);                                  <* 
 *>    x_window = atol (t);                                                           <* 
 *>    DEBUG_YEXEC   yLOG_value   ("x_window"  , x_window);                           <* 
 *>    /+---(save-back)---------------------+/                                        <* 
 *>    if (r_window != NULL)  *r_window = x_window;                                   <* 
 *>    /+---(complete)----------------------+/                                        <* 
 *>    DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);                                     <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

/*> char                                                                              <* 
 *> yexec_data__tty         (char a_env [LEN_HUGE], char r_tty [LEN_LABEL])           <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rce         =  -10;                                                <* 
 *>    char        rc          =    0;                                                <* 
 *>    char       *p           =    0;                                                <* 
 *>    char       *q           =    0;                                                <* 
 *>    int         l           =    0;                                                <* 
 *>    char        x_tty       [LEN_LABEL] = "";                                      <* 
 *>    /+---(default)-----------------------+/                                        <* 
 *>    if (r_tty    != NULL)  strcpy (r_tty, "");                                     <* 
 *>    /+---(find window)-------------------+/                                        <* 
 *>    p = strstr (x_recd, "TTY=");                                                   <* 
 *>    DEBUG_YEXEC   yLOG_point   ("p"         , p);                                  <* 
 *>    if (p == NULL) {                                                               <* 
 *>       DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);                                  <* 
 *>       return 0;                                                                   <* 
 *>    }                                                                              <* 
 *>    DEBUG_YEXEC   yLOG_info    ("p"         , p);                                  <* 
 *>    /+---(find space)--------------------+/                                        <* 
 *>    q = strchr (p, ' ');                                                           <* 
 *>    DEBUG_YEXEC   yLOG_point   ("q"         , q);                                  <* 
 *>    if (q == NULL) {                                                               <* 
 *>       DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);                                  <* 
 *>       return 0;                                                                   <* 
 *>    }                                                                              <* 
 *>    /+---(isolate)-----------------------+/                                        <* 
 *>    l = q - p - 3;                                                                 <* 
 *>    DEBUG_YEXEC   yLOG_value   ("l"         , l);                                  <* 
 *>    ystrlcpy (x_tty, p + 4, l);                                                    <* 
 *>    DEBUG_YEXEC   yLOG_info    ("x_tty"     , x_tty);                              <* 
 *>    /+---(save-back)---------------------+/                                        <* 
 *>    if (r_tty    != NULL)  ystrlcpy (r_tty, x_tty, LEN_LABEL);                     <* 
 *>    /+---(complete)----------------------+/                                        <* 
 *>    DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);                                     <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

char
yexec_data__environ     (int a_rpid, char a_unit, long *r_window, char r_tty [LEN_LABEL], char r_theia_bg [LEN_TERSE], char r_theia_fg [LEN_SHORT])
{
   /*---(locals)-----------+-----+-----+-*/
   int         rce         =  -10;
   int         rc          =    0;
   char        x_file      [LEN_HUND]  = "";
   FILE       *f;
   char        x_env       [LEN_HUGE]  = "";
   int         i           =    0;
   int         l           =    0;
   char       *p           =    0;
   /*> char       *q           =    0;                                                <*/
   /*> char        t           [LEN_LABEL] = "";                                      <*/
   long        x_window    =    0;
   char        x_tty       [LEN_PATH]  = "";
   char        x_theia_bg  [LEN_PATH]  = "";
   char        x_theia_fg  [LEN_PATH]  = "";
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_window   != NULL)  *r_window = 0;
   if (r_tty      != NULL)  strcpy (r_tty , "");
   if (r_theia_bg != NULL)  strcpy (r_theia_bg , "");
   if (r_theia_fg != NULL)  strcpy (r_theia_fg , "");
   /*---(decide file)--------------------*/
   if (a_unit != 'y')  sprintf (x_file, "/proc/%d/environ", a_rpid);
   else                sprintf (x_file, "/tmp/%d_environ" , a_rpid);
   DEBUG_YEXEC   yLOG_info    ("x_file"    , x_file);
   /*---(open proc)----------------------*/
   f = fopen (x_file, "rt");
   DEBUG_YEXEC   yLOG_point   ("f"         , f);
   --rce;  if (f == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read line)---------------------*/
   p = fgets (x_env, LEN_HUGE, f);
   DEBUG_YEXEC   yLOG_point   ("read"      , p);
   /*---(close file)--------------------*/
   rc = fclose (f);
   DEBUG_YEXEC   yLOG_value   ("close"     , rc);
   --rce;  if (rc != 0 || p == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(parse data)--------------------*/
   while (1) {
      if (x_env [i] == '\0' && x_env [i + 1] == '\0')  break;
      if (x_env [i] == '\0')  x_env [i] = ' ';
      ++i;
   }
   l = strlen (x_env);
   if (x_env [l - 1] == '\n')  x_env [--l] = '\0';
   DEBUG_YEXEC   yLOG_value   ("l"         , l);
   DEBUG_YEXEC   yLOG_info    ("x_env"     , x_env);
   /*---(find window)-------------------*/
   if (r_window != NULL) {
      rc = yexec_data__env_var  (x_env, "WINDOWID", NULL, &x_window);
      DEBUG_YEXEC   yLOG_value   ("window"    , rc);
      DEBUG_YEXEC   yLOG_value   ("x_window"  , x_window);
   }
   /*---(find tty)----------------------*/
   if (r_tty    != NULL) {
      rc = yexec_data__env_var  (x_env, "TTY"     , x_tty, NULL);
      DEBUG_YEXEC   yLOG_value   ("tty"       , rc);
      DEBUG_YEXEC   yLOG_info    ("x_tty"     , x_tty);
   }
   /*---(find theia vars)---------------*/
   if (r_theia_bg != NULL) {
      rc = yexec_data__env_var  (x_env, "theia_bg", x_theia_bg, NULL);
      DEBUG_YEXEC   yLOG_value   ("theia_bg"  , rc);
      DEBUG_YEXEC   yLOG_info    ("x_theia_bg", x_theia_bg);
   }
   if (r_theia_fg != NULL) {
      rc = yexec_data__env_var  (x_env, "theia_fg", x_theia_fg, NULL);
      DEBUG_YEXEC   yLOG_value   ("theia_fg"  , rc);
      DEBUG_YEXEC   yLOG_info    ("x_theia_fg", x_theia_fg);
   }
   /*---(save-back)---------------------*/
   if (r_window   != NULL)  *r_window = x_window;
   if (r_tty      != NULL)  ystrlcpy (r_tty     , x_tty     , LEN_LABEL);
   if (r_theia_bg != NULL)  ystrlcpy (r_theia_bg, x_theia_bg, LEN_TERSE);
   if (r_theia_fg != NULL)  ystrlcpy (r_theia_fg, x_theia_fg, LEN_SHORT);
   /*---(complete)----------------------*/
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
yexec_data__ppid        (int a_rpid, char a_unit, char *r_state, int *r_ppid)
{
   /*---(locals)-----------+-----+-----+-*/
   int         rce         =  -10;
   int         rc          =    0;
   char        x_file      [LEN_RECD]  = "";
   FILE       *f;
   char        x_recd      [LEN_RECD]  = "";
   char       *p           = NULL;
   char       *r           = NULL;
   char        c           =    0;
   char        x_state     =    0;
   int         x_ppid      =    0;
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_state   != NULL)  *r_state = '-';
   if (r_ppid    != NULL)  *r_ppid  =  -1;
   /*---(defense)-----------------------*/
   if (a_unit != 'y')  sprintf (x_file, "/proc/%d/stat", a_rpid);
   else                sprintf (x_file, "/tmp/%d_stat" , a_rpid);
   DEBUG_YEXEC   yLOG_info    ("x_file"    , x_file);
   /*---(open proc)----------------------*/
   f = fopen (x_file, "rt");
   DEBUG_YEXEC   yLOG_point   ("f"         , f);
   --rce;  if (f == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read line)---------------------*/
   p = fgets (x_recd, LEN_RECD, f);
   DEBUG_YEXEC   yLOG_point   ("read"      , p);
   /*---(close file)--------------------*/
   rc = fclose (f);
   DEBUG_YEXEC   yLOG_value   ("close"     , rc);
   --rce;  if (rc != 0 || p == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(parse data)--------------------*/
   p = strtok_r (x_recd, " ", &r);
   --rce;  while (p != NULL && c < 4) {
      DEBUG_YEXEC   yLOG_info    ("p"         , p);
      switch (c) {
      case  2 : x_state = p [0];    break;
      case  3 : x_ppid  = atoi (p); break;
      }
      ++c;
      p = strtok_r (NULL  , " ", &r);
   }
   /*---(trouble)-----------------------*/
   DEBUG_YEXEC   yLOG_value   ("c"         , c);
   --rce;  if (c <  4) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)---------------------*/
   if (r_state   != NULL)  *r_state = x_state;
   if (r_ppid    != NULL)  *r_ppid  = x_ppid;
   /*---(complete)----------------------*/
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yEXEC_proc_data         (int a_rpid, char r_public [LEN_TITLE], char r_cmdline [LEN_RECD], long *r_winid, char r_tty [LEN_LABEL], char r_theia_bg [LEN_TERSE], char r_theia_fg [LEN_SHORT], char *r_state, int *r_ppid)
{
   /*---(locals)-----------+-----+-----+-*/
   int         rce         =  -10;
   int         rc          =    0;
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(public name)-------------------*/
   --rce;  if (r_public != NULL) {
      rc = yexec_data__pubname     (a_rpid, '-', r_public);
      DEBUG_YEXEC   yLOG_value   ("pubname"   , rc);
      if (rc < 0) {
         DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(command line)------------------*/
   --rce;  if (r_cmdline != NULL) {
      rc = yexec_data__cmdline     (a_rpid, '-', r_cmdline);
      DEBUG_YEXEC   yLOG_value   ("cmdline"   , rc);
      if (rc < 0) {
         DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(environment)-------------------*/
   --rce;  if (r_winid != NULL || r_tty != NULL || r_theia_bg != NULL || r_theia_fg != NULL) {
      rc = yexec_data__environ     (a_rpid, '-', r_winid, r_tty, r_theia_bg, r_theia_fg);
      DEBUG_YEXEC   yLOG_value   ("environ"   , rc);
      if (rc < 0) {
         DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(parent and state)--------------*/
   --rce;  if (r_state != NULL || r_ppid != NULL) {
      rc = yexec_data__ppid        (a_rpid, '-', r_state, r_ppid);
      DEBUG_YEXEC   yLOG_value   ("ppid"      , rc);
      if (rc < 0) {
         DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(complete)----------------------*/
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      finding eterm data                      ----===*/
/*====================------------------------------------====================*/
static void      o___ETERM___________________o (void) {;}

char
yexec_proc__eterm       (int a_rpid, char a_unit, int *r_uid, char r_home [LEN_PATH], char r_pwd [LEN_PATH], char *r_cabbr, char r_cname [LEN_TERSE], char *r_stype, char r_shex [LEN_TERSE], char *r_rows, char *r_cols)
{
   /*---(locals)-----------+-----+-----+-*/
   int         rce         =  -10;
   int         rc          =    0;
   char        x_file      [LEN_RECD]  = "";
   FILE       *f;
   char        x_recd      [LEN_HUGE]  = "";
   int         i           =    0;
   int         l           =    0;
   char       *p           = NULL;
   char       *r           = NULL;
   char        c           =    0;
   char        x_state     =    0;
   int         x_ppid      =    0;
   char        x_type      =  '·';
   char        t           [LEN_TERSE] = "";
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_uid     != NULL)  *r_uid    = -1;
   if (r_home    != NULL)  ystrlcpy (r_home  , "", LEN_PATH);
   if (r_pwd     != NULL)  ystrlcpy (r_pwd   , "", LEN_PATH);
   if (r_cabbr   != NULL)  *r_cabbr  = '·';
   if (r_cname   != NULL)  ystrlcpy (r_cname , "", LEN_TERSE);
   if (r_stype   != NULL)  *r_stype  = '·';
   if (r_shex    != NULL)  ystrlcpy (r_shex  , "", LEN_TERSE);
   if (r_rows    != NULL)  *r_rows   = 0;
   if (r_cols    != NULL)  *r_cols   = 0;
   /*---(defense)-----------------------*/
   if (a_unit != 'y')  sprintf (x_file, "/proc/%d/environ", a_rpid);
   else                sprintf (x_file, "/tmp/%d_environ" , a_rpid);
   DEBUG_YEXEC   yLOG_info    ("x_file"    , x_file);
   /*---(open proc)----------------------*/
   f = fopen (x_file, "rt");
   DEBUG_YEXEC   yLOG_point   ("f"         , f);
   --rce;  if (f == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read line)---------------------*/
   fgets (x_recd, LEN_HUGE, f);
   while (1) {
      if (x_recd [i] == '\0' && x_recd [i + 1] == '\0')  break;
      if (x_recd [i] == '\0')  x_recd [i] = '';
      ++i;
   }
   l = strlen (x_recd);
   if (x_recd [l - 1] == '\n')  x_recd [--l] = '\0';
   /*> printf ("%70.70s\n", x_recd);                                                  <*/
   /*---(parse up)----------------------*/
   p = strtok_r (x_recd, "", &r);
   --rce;  while (p != NULL && c < 4) {
      DEBUG_YEXEC   yLOG_info    ("p"         , p);
      /*> printf ("å%.6\n", p);                                                       <*/
      switch (p [0]) {
      case 'U'  :
         if (strncmp (p, "UID="       ,  4) == 0 && r_uid   != NULL)  *r_uid  = atoi (p + 4);
         break;
      case 'H'  :
         if (strncmp (p, "HOME="      ,  5) == 0 && r_home  != NULL)  ystrlcpy (r_home, p + 5, LEN_PATH);
         break;
      case 'P'  :
         if (strncmp (p, "PWD="       ,  4) == 0 && r_pwd   != NULL)  ystrlcpy (r_pwd , p + 4, LEN_PATH);
         break;
      case 'C'  :
         if (strncmp (p, "COLUMNS="   ,  8) == 0 && r_cols  != NULL)  *r_cols = atoi (p + 8);
         break;
      case 'R'  :
         if (strncmp (p, "LINES="     ,  6) == 0 && r_rows  != NULL)  *r_rows = atoi (p + 6);
         break;
      case 't'  :
         if (strncmp (p, "theia_text=", 11) == 0) {
            if (r_stype != NULL)   *r_stype = p [12];
            if (r_shex  != NULL)   sprintf (*r_shex , "%2.2s", p + 16);
         }
         if (strncmp (p, "theia_tint=", 11) == 0) {
            if (r_cabbr != NULL)   *r_cabbr = p [12];
            if (r_cname != NULL)   sprintf (*r_cname, "%5.5s", p + 16);
         }
      }
      /*---(next)-----------------------*/
      p = strtok_r (NULL  , "", &r);
   }
   /*---(close file)--------------------*/
   rc = fclose (f);
   DEBUG_YEXEC   yLOG_value   ("close"     , rc);
   --rce;  if (f <  0) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)---------------------*/

   /*---(complete)----------------------*/
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yEXEC_proc_eterm        (int a_rpid, int *r_uid, char r_home [LEN_PATH], char r_pwd [LEN_PATH], char *r_cabbr, char r_cname [LEN_TERSE], char *r_stype, char r_shex [LEN_TERSE], char *r_rows, char *r_cols)
{
   return yexec_proc__eterm (a_rpid, '-', r_uid, r_home, r_pwd, r_cabbr, r_cname, r_stype, r_shex, r_rows, r_cols);
}

char
yEXEC_find_my_eterm     (int a_rpid, int *r_eterm)
{
   /*---(locals)-----------+-----+-----+-*/
   int         rce         =  -10;
   int         rc          =    0;
   int         x_rpid      =    0;
   int         x_ppid      =    0;
   char        x_pubname   [LEN_TITLE] = "";
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(prepare)-----------------------*/
   if (r_eterm != NULL)  *r_eterm = -1;
   x_rpid = a_rpid;
   /*---(climb tree)--------------------*/
   while (x_rpid > 1) {
      /*---(public name)-------------------*/
      rc = yexec_data__pubname     (x_rpid, '-', x_pubname);
      DEBUG_YEXEC   yLOG_value   ("pubname"   , rc);
      --rce;  if (rc < 0) {
         DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_YEXEC   yLOG_info    ("x_pubname" , x_pubname);
      /*---(check)-------------------------*/
      if (strcmp (x_pubname, "Eterm") == 0)  {
         DEBUG_YEXEC   yLOG_note    ("found it");
         if (r_eterm != NULL)  *r_eterm = x_rpid;
         DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
         return 0;
      }
      /*---(find the parent)---------------*/
      rc = yexec_data__ppid        (x_rpid, '-', NULL, &x_ppid);
      DEBUG_YEXEC   yLOG_value   ("ppid"      , rc);
      --rce;  if (rc < 0) {
         DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      /*---(next)--------------------------*/
      x_rpid = x_ppid;
      /*---(done)--------------------------*/
   }
   /*---(not found)---------------------*/
   DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, --rce);
   return rce;
}


static int      s_rpid      =  0;
static char     s_pubname   [LEN_LABEL] = "";
static char     s_cmdline   [LEN_RECD]  = "";
static int      s_count     =  0;

char
yexec_find_child        (int a_rpid, char a_pubname [LEN_TITLE], char a_cmdline [LEN_RECD], char a_state, int a_ppid)
{
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   s_rpid = a_rpid;
   DEBUG_YEXEC   yLOG_value   ("a_rpid"    , a_rpid);
   ystrlcpy (s_pubname, a_pubname, LEN_TITLE);
   DEBUG_YEXEC   yLOG_info    ("a_pudname" , a_pubname);
   ystrlcpy (s_cmdline, a_cmdline, LEN_RECD);
   ++s_count;
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yEXEC_find_eterm_use    (int a_rpid, char *r_lvl, int *r_upid, char r_pubname [LEN_TITLE], char r_cmdline [LEN_RECD], int *r_bash)
{
   /*---(locals)-----------+-----+-----+-*/
   int         rce         =  -10;
   int         rc          =    0;
   int         x_rpid      =    0;
   int         x_ppid      =    0;
   char        x_pubname   [LEN_TITLE] = "";
   char        x_lvl       =   -1;
   int         x_bash      =    0;
   /*---(header)------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_lvl     != NULL)  *r_lvl    = 0;
   if (r_upid    != NULL)  *r_upid   = 0;
   if (r_pubname != NULL)  strcpy (r_pubname, "");
   if (r_cmdline != NULL)  strcpy (r_cmdline, "");
   if (r_bash    != NULL)  *r_bash   = 0;
   /*---(prepare)-----------------------*/
   x_ppid  = a_rpid;
   s_rpid  = 0;
   ystrlcpy (s_pubname, "", LEN_LABEL);
   ystrlcpy (s_cmdline, "", LEN_RECD);
   s_count = 1;
   /*---(walk down)---------------------*/
   while (s_count != 0) {
      s_count = 0;
      rc = yEXEC_data_filter (0, NULL, x_ppid, yexec_find_child);
      /*> DEBUG_YEXEC  yLOG_complex ("s_count"   , "%4d, %2d, %6d, %s, %s", rc, s_count, s_rpid, s_pubname, s_cmdline);   <*/
      x_ppid = s_rpid;
      ++x_lvl;
      DEBUG_YEXEC  yLOG_complex ("s_count"   , "%4d, %2d, %6d, %s", rc, s_count, s_rpid, s_pubname);
      if (x_lvl == 1) x_bash = s_rpid;
   }
   /*---(save back)---------------------*/
   if (r_lvl     != NULL)  *r_lvl    = x_lvl;
   if (r_upid    != NULL)  *r_upid   = s_rpid;
   if (r_pubname != NULL)  ystrlcpy (r_pubname, s_pubname, LEN_TITLE);
   if (r_cmdline != NULL)  ystrlcpy (r_cmdline, s_cmdline, LEN_RECD);
   if (r_bash    != NULL)  *r_bash   = x_bash;
   /*---(not found)---------------------*/
   DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, 0);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                    walk the proc directory                   ----===*/
/*====================------------------------------------====================*/
static void      o___WALKING_________________o (void) {;}

static DIR        *s_dir       = NULL;
static tDIRENT    *s_file      = NULL;

char
yexec_data__open        (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YEXEC   yLOG_senter  (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_YEXEC   yLOG_spoint  (s_dir);
   --rce;  if (s_dir != NULL) {
      DEBUG_YEXEC   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(open)---------------------------*/
   DEBUG_YEXEC   yLOG_snote   ("/proc");
   s_dir = opendir ("/proc");
   DEBUG_YEXEC   yLOG_spoint  (s_dir);
   --rce;  if (s_dir == NULL) {
      DEBUG_YEXEC   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_YEXEC   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char
yexec_data__close       (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YEXEC   yLOG_senter  (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_YEXEC   yLOG_spoint  (s_dir);
   --rce;  if (s_dir == NULL) {
      DEBUG_YEXEC   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(close)--------------------------*/
   rc = closedir (s_dir);
   DEBUG_YEXEC   yLOG_sint    (rc);
   --rce;  if (rc < 0) {
      DEBUG_YEXEC   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(ground)-------------------------*/
   s_dir = NULL;
   DEBUG_YEXEC   yLOG_spoint  (s_dir);
   /*---(complete)-----------------------*/
   DEBUG_YEXEC   yLOG_sexit   (__FUNCTION__);
   return 0;
}

char
yEXEC_data_filter       (int a_rpid, char a_pubname [LEN_TITLE], int a_ppid, void *f_callback)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   tDIRENT    *x_file      = NULL;
   int         x_rpid      =    0;
   char        x_pubname   [LEN_TITLE] = "";
   char        x_cmdline   [LEN_RECD]  = "";
   char        x_state     =    0;
   int         x_ppid      =    0;
   char      (*x_callback)   (int a_rpid, char a_pubname [LEN_TITLE], char a_cmdline [LEN_RECD], char a_state, int a_ppid);
   char        x_call      =  '-';
   int         c           =    0;
   /*---(header)-------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_YEXEC  yLOG_point   ("f_callback", f_callback);
   --rce;  if (f_callback == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_callback = f_callback;
   /*---(open)---------------------------*/
   rc = yexec_data__open ();
   DEBUG_YEXEC   yLOG_value   ("open"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(walk files)---------------------*/
   DEBUG_YEXEC   yLOG_note    ("walk through processes");
   while ((x_file = readdir (s_dir)) != NULL) {
      /*---(simple filtering)------------*/
      DEBUG_YEXEC   yLOG_info    ("d_name"    , x_file->d_name);
      if (strchr (YSTR_NUMBER, x_file->d_name [0]) == NULL) {
         DEBUG_YEXEC   yLOG_note    ("not leading number, skipping");
         continue;
      }
      x_rpid = atoi (x_file->d_name);
      DEBUG_YEXEC   yLOG_value   ("x_rpid"    , x_rpid);
      if (x_rpid <= 0) {
         DEBUG_YEXEC   yLOG_note    ("not a process entry, skipping");
         continue;
      }
      /*---(public name)-----------------*/
      rc = yexec_data__pubname     (x_rpid, '-', x_pubname);
      DEBUG_YEXEC   yLOG_value   ("pubname"   , rc);
      if (rc < 0) {
         DEBUG_YEXEC   yLOG_note    ("can not get the pubname, skipping");
         continue;
      }
      /*---(parent and state)------------*/
      rc = yexec_data__ppid        (x_rpid, '-', &x_state, &x_ppid);
      DEBUG_YEXEC   yLOG_value   ("ppid"      , rc);
      --rce;  if (rc < 0) {
         DEBUG_YEXEC   yLOG_note    ("can not get ppid, skipping");
         continue;
      }
      DEBUG_YEXEC   yLOG_char    ("x_state"   , x_state);
      --rce;  if (x_state == 'Z') {
         DEBUG_YEXEC   yLOG_note    ("zombie process, skipping");
         continue;
      }
      /*---(figure out callback)---------*/
      x_call = '-';
      if (a_pubname != NULL && strcmp (a_pubname, x_pubname) == 0) {
         DEBUG_YEXEC   yLOG_note    ("FOUND on pubname");
         x_call = 'y';
      }
      else if (a_rpid    != 0    && a_rpid == x_rpid) {
         DEBUG_YEXEC   yLOG_note    ("FOUND on rpid (its own pid)");
         x_call = 'y';
      }
      else if (a_ppid    != 0    && a_ppid == x_ppid) {
         DEBUG_YEXEC   yLOG_note    ("FOUND on ppid (parent's pid)");
         x_call = 'y';
      }
      if (x_call != 'y') {
         DEBUG_YEXEC   yLOG_note    ("ignore entry");
         continue;
      }
      /*---(command line)----------------*/
      rc = yexec_data__cmdline     (x_rpid, '-', x_cmdline);
      DEBUG_YEXEC   yLOG_value   ("cmdline"   , rc);
      if (rc < 0) {
         DEBUG_YEXEC   yLOG_note    ("can not get the command line, skipping");
         continue;
      }
      /*---(callback)--------------------*/
      DEBUG_YEXEC   yLOG_note    ("CALLBACK");
      rc = x_callback (x_rpid, x_pubname, x_cmdline, x_state, x_ppid);
      DEBUG_YEXEC   yLOG_value   ("callback"  , rc);
      /*---(done)------------------------*/
   }
   /*---(close)--------------------------*/
   rc = yexec_data__close ();
   DEBUG_YEXEC   yLOG_value   ("close"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return rc;
}

char
yEXEC_data_windows      (void *f_callback)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   tDIRENT    *x_file      = NULL;
   char        x_pubname   [LEN_TITLE] = "";
   int         x_rpid      =    0;
   int         x_ppid      =    0;
   int         x_curr      =    0;
   char        x_state     =    0;
   char      (*x_callback)   (int a_rpid, int a_ppid, long a_window);
   long        x_window    =    0;
   /*---(header)-------------------------*/
   DEBUG_YEXEC   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_YEXEC  yLOG_point   ("f_callback", f_callback);
   --rce;  if (f_callback == NULL) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_callback = f_callback;
   /*---(open)---------------------------*/
   rc = yexec_data__open ();
   DEBUG_YEXEC   yLOG_value   ("open"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(walk files)---------------------*/
   DEBUG_YEXEC   yLOG_note    ("walk through processes");
   while ((x_file = readdir (s_dir)) != NULL) {
      /*---(simple filtering)------------*/
      DEBUG_YEXEC   yLOG_info    ("d_name"    , x_file->d_name);
      if (strchr (YSTR_NUMBER, x_file->d_name [0]) == NULL) {
         DEBUG_YEXEC   yLOG_note    ("not leading number, skipping");
         continue;
      }
      x_rpid = atoi (x_file->d_name);
      DEBUG_YEXEC   yLOG_value   ("x_rpid"    , x_rpid);
      if (x_rpid <= 0) {
         DEBUG_YEXEC   yLOG_note    ("not a process entry, skipping");
         continue;
      }
      /*---(parent and state)------------*/
      x_ppid = 9999;
      x_curr = x_rpid;
      while (x_ppid > 1) {
         rc = yexec_data__ppid        (x_curr, '-', &x_state, &x_ppid);
         DEBUG_YEXEC   yLOG_value   ("ppid"      , rc);
         --rce;  if (rc < 0) {
            DEBUG_YEXEC   yLOG_note    ("can not get ppid, skipping");
            break;
         }
         DEBUG_YEXEC   yLOG_char    ("x_state"   , x_state);
         --rce;  if (x_state == 'Z') {
            DEBUG_YEXEC   yLOG_note    ("zombie process, skipping");
            break;
         }
         /*---(public name)-----------------*/
         rc = yexec_data__pubname     (x_curr, '-', x_pubname);
         DEBUG_YEXEC   yLOG_value   ("pubname"   , rc);
         if (rc < 0) {
            DEBUG_YEXEC   yLOG_note    ("can not get the pubname, skipping");
            break;
         }
         DEBUG_YEXEC   yLOG_info    ("x_pubname" , x_pubname);
         if (strncmp (x_pubname, "Eterm", 5) == 0)  break;
         x_curr = x_ppid;
      }
      if (strncmp (x_pubname, "Eterm", 5) != 0) {
         DEBUG_YEXEC   yLOG_note    ("parent not an eterm");
         continue;
      }
      /*---(figure out callback)---------*/
      DEBUG_YEXEC   yLOG_note    ("CALLBACK");
      rc = x_callback (x_rpid, x_curr, x_window);
      DEBUG_YEXEC   yLOG_value   ("callback"  , rc);
      /*---(done)------------------------*/
   }
   /*---(close)--------------------------*/
   rc = yexec_data__close ();
   DEBUG_YEXEC   yLOG_value   ("close"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_YEXEC   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_YEXEC   yLOG_exit    (__FUNCTION__);
   return rc;
}


