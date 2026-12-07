/*============================[[    beg-code    ]]============================*/
/*········´ ´···············guard·´ ´·········································*/
#ifndef     YEXEC_solo_guard
#define     YEXEC_solo_guard        loaded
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
#include    <ySTR_solo.h>
#include    <sys/wait.h>            /* sigaction, waitpid, wait4              */
#include    <yLOG.h>                /* CUSTOM : heatherly debugging framework */
#include    <yURG.h>                /* CUSTOM : heatherly debugging framework */
/*········´ ´·····················´ ´·········································*/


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
/*> char*       yexec_uage              (ullong a_beg, ullong a_end, char c_fmt);     <*/
/*> char*       yexec_usize             (ullong a_bytes, char c_fmt);                 <*/
/*········· ´······················ ´·········································*/


#endif
