/*===[[ HEADER GUARD ]]=======================================================*/
#ifndef yexec_sguard
#define yexec_sguard loaded

#include    <ySTR_solo.h>
#include    <sys/wait.h>          /* sigaction, waitpid, wait4                   */
#include    <yLOG.h>         /* CUSTOM : heatherly debugging framework        */
#include    <yURG.h>         /* CUSTOM : heatherly debugging framework        */


typedef     unsigned long long      ullong;



/*---(normal)----------------------------*/
#define     YEXEC_RUNNING  'r'
#define     YEXEC_NORMAL   'n'
#define     YEXEC_ALREADY  'A'

/*---(murdered)--------------------------*/
#define     YEXEC_KILLED   'T'
#define     YEXEC_KILLS    "T"

/*---(execution ended in failure)--------*/
#define     YEXEC_FAILURE  'F'
#define     YEXEC_WARNING  'w'
#define     YEXEC_FAILS    "Fw"

/*---(could not run)---------------------*/
#define     YEXEC_NOSUCH   '#'
#define     YEXEC_NOTREAL  '?'
#define     YEXEC_NOCHMOD  '{'
#define     YEXEC_BADLOG   '|'
#define     YEXEC_NOTEXEC  '}'
#define     YEXEC_NOPERM   '~'
#define     YEXEC_BADDS    "#?{|}~"

/*---(go boom)---------------------------*/
#define     YEXEC_SEGV     'M'
#define     YEXEC_USER     'H'
#define     YEXEC_LIMIT    'L'
#define     YEXEC_DIED     'd'
#define     YEXEC_ERROR    'e'
#define     YEXEC_BOOMS    "MHLde"



/*===[[ yEXEC_uver.h ]]=======================================================*/
/*········· ´······················ ´·········································*/
char        yexec_uparse            (char a_cmd [LEN_FULL], char *r_argc, char *r_argv [], char r_disp [LEN_FULL]);
/*········· ´······················ ´·········································*/
int         yexec_ufork             (char a_cmd [LEN_FULL]);
char        yexec_uwait             (int a_rpid, char r_label [LEN_LABEL]);
/*········· ´······················ ´·········································*/
char*       yexec_uage              (ullong a_beg, ullong a_end, char c_fmt);
char*       yexec_usize             (ullong a_bytes, char c_fmt);
/*········· ´······················ ´·········································*/


#endif
