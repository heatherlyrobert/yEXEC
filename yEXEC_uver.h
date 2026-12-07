/*============================[[    beg-code    ]]============================*/
/*········´ ´···············guard·´ ´·········································*/
#ifndef     YEXEC_uver_guard
#define     YEXEC_uver_guard        loaded
/*········´ ´·····················´ ´·········································*/



/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/
/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2011 robert.s.heatherly at balsashrike at gmail dot com"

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



/*········´ ´·············headers·´ ´·········································*/
#include    "yEXEC_solo.h"
/*········´ ´·····················´ ´·········································*/



/*
 *  fork/execv does NOT use $PATH so the command must include
 *  a full path name
 *
 *  execv   takes arguments, but keeps existing environment
 *  execve  takes arguments, ERASES/REPLACES existing environment
 *
 */

char
yexec_uparse            (char a_cmd [LEN_FULL], char *r_argc, char *r_argv [], char r_disp [LEN_FULL])
{
   /*---(locals)-------------------------*/
   char        rce         =  -10;
   int         l           =    0;          /* source length                  */
   int         n           =    0;          /* maximum source length          */
   char        c           =    0;          /* argument count                 */
   int         i           =    0;          /* position count                 */
   char        x_double    =  '-';
   char       *x_dir       = NULL;
   static char x_final     [LEN_FULL]  = "";
   /*---(header)-------------------------*/
   DEBUG_YEXEC  yLOG_enter   (__FUNCTION__);
   /*---(defaults)-----------------------*/
   if (r_argc != NULL)  *r_argc = 0;
   if (r_argv != NULL)  for (i = 0; i < LEN_TERSE; ++i)  r_argv [i] = NULL;
   /*---(defense)------------------------*/
   DEBUG_YEXEC  yLOG_point   ("a_cmd"     , a_cmd);
   --rce;  if (a_cmd == NULL) {
      DEBUG_YEXEC  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YEXEC  yLOG_info    ("a_cmd"     , a_cmd);
   DEBUG_YEXEC  yLOG_point   ("r_argc"    , r_argc);
   --rce;  if (r_argc == NULL) {
      DEBUG_YEXEC  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YEXEC  yLOG_point   ("r_argv"    , r_argv);
   --rce;  if (r_argv == NULL) {
      DEBUG_YEXEC  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare)------------------------*/
   l = strlen (a_cmd);
   DEBUG_YEXEC  yLOG_value   ("l"         , l);
   /*---(copy source)--------------------*/
   strlcpy (x_final, a_cmd, LEN_FULL);
   r_argv [c] = x_final;
   /*---(process string)-----------------*/
   for (i = 0; i < l; ++i) {
      /*---(header)----------------------*/
      DEBUG_YEXEC  yLOG_complex ("position"  , "x_final [%3d]=%c/%03d, c=%3d", i, x_final [i], x_final [i], c);
      /*---(escaped quotes)--------------*/
      if (x_final [i] == '\\') {
         DEBUG_YEXEC  yLOG_note    ("escaped character");
         if (x_final [i + 1] == '\'')  { ++i; continue; }
         if (x_final [i + 1] == '"')   { ++i; continue; }
      }
      /*---(char literals)---------------*/
      if (x_final [i] == '\'') {
         DEBUG_YEXEC  yLOG_note    ("character literal");
         if (x_final [i + 1] == '\\' && x_final [i + 3] == '\'') { i += 3;  continue; }
         else if (x_final [i + 2] == '\'')                       { i += 2;  continue; }
      }
      /*---(double quotes)---------------*/
      if (x_final [i] == '"') {
         if (x_double == '-')  {
            DEBUG_YEXEC  yLOG_note    ("openning double quote");
            x_double = 'y'; 
            continue;
         } else {
            DEBUG_YEXEC  yLOG_note    ("closing double quote");
            x_double = '-';
            continue;
         }
      }
      if (x_double == 'y') {
         DEBUG_YEXEC  yLOG_note    ("double quoted (protected)");
         continue;
      }
      /*---(find gaps)-------------------*/
      if (x_final [i] == ' ' || x_final [i] == '\t')  {
         DEBUG_YEXEC  yLOG_note    ("unquoted gap marker (nulling)");
         if (c >= LEN_TERSE - 2)  break;
         x_final [i] = '¤';
         while (x_final [i + 1] == ' ' || x_final [i] == '\t') {
            x_final [++i] = '¤';
         }
         if (x_final [i + 1] != '\0')  r_argv [++c] = x_final + i + 1;
         continue;
      }
      /*---(done)------------------------*/
   }
   DEBUG_YEXEC  yLOG_value   ("c"         , c);
   /*---(update)-------------------------*/
   if (r_disp != NULL)   strlcpy  (r_disp, x_final, LEN_FULL);
   if (r_argc != NULL)  *r_argc = c + 1;
   /*---(update final)-------------------*/
   l = strlen (x_final);
   for (i = 0; i < l; ++i)   if (x_final [i] == '¤')  x_final [i] = '\0';
   /*---(complete)-----------------------*/
   DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
   return 0;
}

int
yexec_ufork             (char a_cmd [LEN_FULL])
{
   /*---(locals)-----------+-----------+-*/
   int         rce         =  -10;
   char        rc          =    0;
   int         x_rpid      =   -1;
   char        x_cmd       [LEN_FULL]  = "";
   char        x_argc      =    0;
   char       *x_argv [LEN_TERSE];
   char        x_disp      [LEN_FULL]  = "";
   char        l           =    0;
   char        i           =    0;
   /*---(header)-------------------------*/
   DEBUG_YEXEC  yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_YEXEC  yLOG_point   ("a_cmd"     , a_cmd);
   --rce;  if (a_cmd     == NULL) {
      DEBUG_YEXEC  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YEXEC  yLOG_info    ("a_cmd"     , a_cmd);
   --rce;  if (a_cmd [0] == '\0') {
      DEBUG_YEXEC  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(parse)--------------------------*/
   rc = yexec_uparse (a_cmd, &x_argc, x_argv, x_disp);
   DEBUG_YEXEC  yLOG_value   ("uparse"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_YEXEC  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   l = strlen (x_argv [2]);
   DEBUG_YEXEC  yLOG_value   ("x_argc"    , x_argc);
   DEBUG_YEXEC  yLOG_info    ("x_disp"    , x_disp);
   for (i = 0; i < x_argc; ++i) {
      DEBUG_YEXEC  yLOG_complex ("argv"      , "%d å%sæ", i, x_argv [i]);
   }
   /*---(fork off to execute)------------*/
   x_rpid = fork    ();
   DEBUG_YEXEC  yLOG_value   ("x_rpid"    , x_rpid);
   /*---(failed)------------------------*/
   --rce;  if (x_rpid < 0) {
      DEBUG_YEXEC  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(i am parent)-------------------*/
   --rce;  if (x_rpid > 0) {
      DEBUG_YEXEC  yLOG_note    ("am parent");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return x_rpid;
   }
   /*---(i am child)---------------------*/
   DEBUG_YEXEC  yLOG_note    ("am clild");
   rc = execv  (x_argv [0], x_argv);
   DEBUG_YEXEC  yLOG_value   ("execve"    , rc);
   /*---(fall-through)-------------------*/
   --rce;
   DEBUG_YEXEC  yLOG_exitr   (__FUNCTION__, rce);
   _exit (rce);    /* must use _exit to get out properly                       */
}

char
yexec_uwait             (int a_rpid, char r_label [LEN_LABEL])
{
   /*---(locals)-------------------------*/
   int       rc        =    0;
   int       x_status  =    0;
   int       x_signal  =    0;
   char      x_rc      =    0;
   /*---(header)-------------------------*/
   DEBUG_YEXEC  yLOG_enter   (__FUNCTION__);
   /*---(check status)------------------*/
   rc = wait4 (a_rpid, &x_status, WNOHANG, NULL);
   DEBUG_YEXEC  yLOG_value   ("wait4"     , rc);
   /*---(handle no such child)----------*/
   if (rc == -1)  {
      DEBUG_YEXEC  yLOG_note    ("NO_SUCH");
      if (r_label != NULL)  strcpy (r_label, "NO_SUCH");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_NOSUCH;
   }
   /*---(handle running)----------------*/
   if (rc == 0)   {
      DEBUG_YEXEC  yLOG_note    ("running");
      if (r_label != NULL)  strcpy (r_label, "running");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_RUNNING;
   }
   /*---(handle signal termed)----------*/
   if (!WIFEXITED (x_status)) {
      if (WIFSIGNALED (x_status)) {
         x_signal = WTERMSIG (x_status);
         switch (x_signal) {
         case SIGTERM : case SIGKILL : case SIGQUIT : case SIGABRT :
            DEBUG_YEXEC  yLOG_note    ("KILLED");
            if (r_label != NULL)  strcpy (r_label, "KILLED" );
            DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
            return YEXEC_KILLED; break;
         case SIGSEGV : case SIGFPE  : case SIGILL  : case SIGBUS  :
         case SIGPIPE : case SIGSYS  :
            DEBUG_YEXEC  yLOG_note    ("GO_BOOM");
            if (r_label != NULL)  strcpy (r_label, "GO_BOOM");
            DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
            return YEXEC_SEGV; break;
         case SIGHUP  : case SIGALRM : case SIGUSR1 : case SIGUSR2 :
         case SIGSTOP : case SIGTSTP : case SIGTTIN : case SIGTTOU : case SIGURG  :
            DEBUG_YEXEC  yLOG_note    ("STOPPED");
            if (r_label != NULL)  strcpy (r_label, "STOPPED");
            DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
            return YEXEC_USER; break;
         case SIGXCPU : case SIGXFSZ :
            DEBUG_YEXEC  yLOG_note    ("LIMITED");
            if (r_label != NULL)  strcpy (r_label, "LIMITED");
            DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
            return YEXEC_LIMIT; break;
         default   :
            DEBUG_YEXEC  yLOG_note    ("DIED");
            if (r_label != NULL)  strcpy (r_label, "DIED");
            DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
            return YEXEC_DIED;
         }
      }
      DEBUG_YEXEC  yLOG_note    ("ERROR (default)");
      if (r_label != NULL)  strcpy (r_label, "ERROR");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_ERROR;
   }
   /*---(gather return code)------------*/
   x_rc = WEXITSTATUS (x_status);
   /*---(handle launch failures)--------*/
   if (x_rc == 127)            {
      DEBUG_YEXEC  yLOG_note    ("LAUNCH FAIL");
      if (r_label != NULL)  strcpy (r_label, "LAUNCH FAIL");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_NOTREAL;
   }
   /*---(handle completed)--------------*/
   if (x_rc == 0)              {
      DEBUG_YEXEC  yLOG_note    ("NORMAL");
      if (r_label != NULL)  strcpy (r_label, "NORMAL" );
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_NORMAL;
   }
   /*---(handle errors)-----------------*/
   if (x_rc == -YEXEC_NOPERM)  {
      DEBUG_YEXEC  yLOG_note    ("BADPERM");
      if (r_label != NULL)  strcpy (r_label, "BADPERM");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_NOPERM; 
   }
   if (x_rc == -YEXEC_NOTEXEC) {
      DEBUG_YEXEC  yLOG_note    ("NOTEXEC");
      if (r_label != NULL)  strcpy (r_label, "NOTEXEC");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_NOTEXEC;
   }
   if (x_rc == -YEXEC_NOCHMOD) {
      DEBUG_YEXEC  yLOG_note    ("NOCHMOD");
      if (r_label != NULL)  strcpy (r_label, "NOCHMOD");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_NOCHMOD;
   }
   if (x_rc == SIGTERM)        {
      DEBUG_YEXEC  yLOG_note    ("SIGTERM");
      if (r_label != NULL)  strcpy (r_label, "SIGTERM");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_KILLED; 
   }
   if (x_rc <    0)            {
      DEBUG_YEXEC  yLOG_note    ("FAILURE");
      if (r_label != NULL)  strcpy (r_label, "FAILURE");
      DEBUG_YEXEC  yLOG_exit    (__FUNCTION__);
      return YEXEC_FAILURE;
   }
   /*---(handle warnings)---------------*/
   DEBUG_YEXEC  yLOG_note    ("WARNING");
   if (r_label != NULL)  strcpy (r_label, "WARNING");
   return YEXEC_WARNING;
}

/*> char*                                                                                        <* 
 *> yexec_uage              (ullong a_beg, ullong a_end, char c_fmt)                             <* 
 *> {                                                                                            <* 
 *>    /+---(locals)-------------------------+/                                                  <* 
 *>    char        rce         =  -10;                                                           <* 
 *>    ullong      x_age       =    0;                                                           <* 
 *>    char        x_unit      =  's';                                                           <* 
 *>    static char x_pretty    [LEN_SHORT] = "  ·";                                              <* 
 *>    static     *x_valid     = "-·uU";                                                         <* 
 *>    /+---(header)-------------------------+/                                                  <* 
 *>    DEBUG_YEXEC  yLOG_senter  (__FUNCTION__);                                                 <* 
 *>    /+---(defense)------------------------+/                                                  <* 
 *>    DEBUG_YEXEC  yLOG_schar   (c_fmt);                                                        <* 
 *>    DEBUG_YEXEC  yLOG_snote   (x_valid);                                                      <* 
 *>    --rce;  if (c_fmt == 0 || strchr (x_valid, c_fmt) == NULL) {                              <* 
 *>       DEBUG_YEXEC  yLOG_snote   ("format not valid");                                        <* 
 *>       DEBUG_YEXEC  yLOG_sexitr  (__FUNCTION__, rce);                                         <* 
 *>       return "#/f";                                                                          <* 
 *>    }                                                                                         <* 
 *>    DEBUG_YEXEC  yLOG_sint    (a_beg);                                                        <* 
 *>    DEBUG_YEXEC  yLOG_sint    (a_end);                                                        <* 
 *>    --rce;  if (a_end < a_beg) {   /+ cur < beg (past)   +/                                   <* 
 *>       DEBUG_YEXEC  yLOG_snote   ("a_end < a_beg");                                           <* 
 *>       DEBUG_YEXEC  yLOG_sexitr  (__FUNCTION__, rce);                                         <* 
 *>       return "#/p";                                                                          <* 
 *>    }                                                                                         <* 
 *>    /+---(figure age)---------------------+/                                                  <* 
 *>    x_age = a_end - a_beg;                                                                    <* 
 *>    DEBUG_YEXEC  yLOG_sint    (x_age);                                                        <* 
 *>    --rce;  if (x_age >  90) {                                                                <* 
 *>       x_age /= 60; x_unit = 'm';  /+ minutes +/                                              <* 
 *>       if (x_age >= 60) {                                                                     <* 
 *>          x_age /= 60; x_unit = 'h';  /+ hours +/                                             <* 
 *>          if (x_age >= 24) {                                                                  <* 
 *>             x_age /= 24; x_unit = 'd';  /+ days +/                                           <* 
 *>             if (x_age >= 30) {                                                               <* 
 *>                x_age /= 30; x_unit = 'o';  /+ months avg 30 days +/                          <* 
 *>                if (x_age >= 12) {                                                            <* 
 *>                   x_age /= 12; x_unit = 'y';  /+ year +/                                     <* 
 *>                   if (x_age >= 100) {                                                        <* 
 *>                      x_age /= 100; x_unit = 'c';  /+ century +/                              <* 
 *>                      if (x_age >= 100) {                                                     <* 
 *>                         x_age /= 100; x_unit = 'ê';   /+ myriad 10,000 +/                    <* 
 *>                         if (x_age >= 100) {                                                  <* 
 *>                            x_age /= 100; x_unit = 'ò';   /+ millions +/                      <* 
 *>                            if (x_age >= 100) {                                               <* 
 *>                               DEBUG_YEXEC  yLOG_snote   ("diff a_beg vs a_end too large");   <* 
 *>                               DEBUG_YEXEC  yLOG_sexitr  (__FUNCTION__, rce);                 <* 
 *>                               return "#/h";   /+ huge date 100 years +/                      <* 
 *>                            }                                                                 <* 
 *>                         }                                                                    <* 
 *>                      }                                                                       <* 
 *>                   }                                                                          <* 
 *>                }                                                                             <* 
 *>             }                                                                                <* 
 *>          }                                                                                   <* 
 *>       }                                                                                      <* 
 *>    }                                                                                         <* 
 *>    DEBUG_YEXEC  yLOG_schar   (x_unit);                                                       <* 
 *>    DEBUG_YEXEC  yLOG_sint    (x_age);                                                        <* 
 *>    /+---(adjust for format)--------------+/                                                  <* 
 *>    if (c_fmt != 0 && strchr ("uU", c_fmt) != NULL) {                                         <* 
 *>       switch (x_unit) {                                                                      <* 
 *>       case 'o' :  x_unit = 'M';  break;                                                      <* 
 *>       case 'y' :  x_unit = 'Y';  break;                                                      <* 
 *>       case 'c' :  x_unit = 'C';  break;                                                      <* 
 *>       }                                                                                      <* 
 *>       DEBUG_YEXEC  yLOG_schar   (x_unit);                                                    <* 
 *>    }                                                                                         <* 
 *>    /+---(make)---------------------------+/                                                  <* 
 *>    if (x_age == 0)    strcpy  (x_pretty, " <s");                                             <* 
 *>    else               sprintf (x_pretty, "%2d%c", x_age, x_unit);                            <* 
 *>    DEBUG_YEXEC  yLOG_snote   (x_pretty);                                                     <* 
 *>    /+---(check for fill)-----------------+/                                                  <* 
 *>    if (c_fmt != 0 && strchr ("·U", c_fmt) != NULL) {                                         <* 
 *>       if (x_pretty [0] == ' ')  x_pretty [0] = '·';                                          <* 
 *>       DEBUG_YEXEC  yLOG_snote   (x_pretty);                                                  <* 
 *>    }                                                                                         <* 
 *>    /+---(complete)-----------------------+/                                                  <* 
 *>    DEBUG_YEXEC  yLOG_sexit   (__FUNCTION__);                                                 <* 
 *>    return x_pretty;                                                                          <* 
 *> }                                                                                            <*/

/*> char*                                                                                <* 
 *> yexec_usize             (ullong a_bytes, char c_fmt)                                 <* 
 *> {                                                                                    <* 
 *>    /+---(locals)-------------------------+/                                          <* 
 *>    char        rce         =  -10;                                                   <* 
 *>    ullong      x_size      =    0;                                                   <* 
 *>    char        x_unit      =  '´';                                                   <* 
 *>    int         x_mult      = 1000;                                                   <* 
 *>    static char x_pretty    [LEN_SHORT] = "··-·";                                     <* 
 *>    static     *x_valid     = "-·uU";                                                 <* 
 *>    /+---(header)-------------------------+/                                          <* 
 *>    DEBUG_YEXEC  yLOG_senter  (__FUNCTION__);                                         <* 
 *>    /+---(defense)------------------------+/                                          <* 
 *>    DEBUG_YEXEC  yLOG_schar   (c_fmt);                                                <* 
 *>    DEBUG_YEXEC  yLOG_snote   (x_valid);                                              <* 
 *>    --rce;  if (c_fmt == 0 || strchr (x_valid, c_fmt) == NULL) {                      <* 
 *>       DEBUG_YEXEC  yLOG_snote   ("format not valid");                                <* 
 *>       DEBUG_YEXEC  yLOG_sexitr  (__FUNCTION__, rce);                                 <* 
 *>       return "#/fm";                                                                 <* 
 *>    }                                                                                 <* 
 *>    /+---(check trival size)--------------+/                                          <* 
 *>    x_size  = a_bytes;                                                                <* 
 *>    DEBUG_YEXEC  yLOG_sint    (x_size);                                               <* 
 *>    /+---(figure size)--------------------+/                                          <* 
 *>    if (x_size >= x_mult) {                                                           <* 
 *>       x_size /= x_mult; x_unit  = 'k';                                               <* 
 *>       if (x_size >= x_mult) {                                                        <* 
 *>          x_size /= x_mult; x_unit  = 'm';                                            <* 
 *>          if (x_size >= x_mult) {                                                     <* 
 *>             x_size /= x_mult; x_unit  = 'g';                                         <* 
 *>             if (x_size >= x_mult) {                                                  <* 
 *>                x_size /= x_mult; x_unit  = 't';                                      <* 
 *>                if (x_size >= x_mult) {                                               <* 
 *>                   x_size /= x_mult; x_unit  = 'p';                                   <* 
 *>                   if (x_size >= x_mult) {                                            <* 
 *>                      x_size /= x_mult; x_unit  = 'e';                                <* 
 *>                      if (x_size >= 10) {                                             <* 
 *>                         DEBUG_YEXEC  yLOG_snote   ("size too large >10 exabytes");   <* 
 *>                         strcpy (x_pretty, "#/hu");  /+ 1,000+ exabytes +/            <* 
 *>                         DEBUG_YEXEC  yLOG_sexit   (__FUNCTION__);                    <* 
 *>                         return x_pretty;                                             <* 
 *>                      }                                                               <* 
 *>                   }                                                                  <* 
 *>                }                                                                     <* 
 *>             }                                                                        <* 
 *>          }                                                                           <* 
 *>       }                                                                              <* 
 *>    }                                                                                 <* 
 *>    DEBUG_YEXEC  yLOG_schar   (x_unit);                                               <* 
 *>    DEBUG_YEXEC  yLOG_sint    (x_size);                                               <* 
 *>    /+---(adjust for format)--------------+/                                          <* 
 *>    if (c_fmt != 0 && strchr ("uU", c_fmt) != NULL) {                                 <* 
 *>       x_unit = toupper (x_unit);                                                     <* 
 *>       DEBUG_YEXEC  yLOG_schar   (x_unit);                                            <* 
 *>    }                                                                                 <* 
 *>    /+---(save-back)----------------------+/                                          <* 
 *>    if (x_size == 0)     strcpy  (x_pretty, "  <´");                                  <* 
 *>    else                 sprintf (x_pretty, "%3d%c", x_size, x_unit);                 <* 
 *>    DEBUG_YEXEC  yLOG_snote   (x_pretty);                                             <* 
 *>    /+---(check for fill)-----------------+/                                          <* 
 *>    if (c_fmt != 0 && strchr ("·U", c_fmt) != NULL) {                                 <* 
 *>       if (x_pretty [0] == ' ')  x_pretty [0] = '·';                                  <* 
 *>       if (x_pretty [1] == ' ')  x_pretty [1] = '·';                                  <* 
 *>       DEBUG_YEXEC  yLOG_snote   (x_pretty);                                          <* 
 *>    }                                                                                 <* 
 *>    /+---(complete)-----------------------+/                                          <* 
 *>    DEBUG_YEXEC  yLOG_sexit   (__FUNCTION__);                                         <* 
 *>    return x_pretty;                                                                  <* 
 *> }                                                                                    <*/

#endif
