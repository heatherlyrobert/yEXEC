/*============================[[    beg-code    ]]============================*/
/*········´ ´···············guard·´ ´·········································*/
#ifndef     YEXEC_priv_guard
#define     YEXEC_priv_guard        loaded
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



/*===[[ HEADER ]]=============================================================*/
/*                      ´·········1·········2·········3·········4·········5·········6·········7*/
/*--------- 12345678901 ´123456789-123456789-123456789-123456789-123456789-123456789-123456789-*/
/*········· ··········· ´·····························´········································*/
#define     P_NAME      "yEXEC"
#define     P_FOCUS     "PS (programming support)"
#define     P_NICHE     "ex (process execution)"
#define     P_SUBJECT   "process control"
#define     P_PURPOSE   "clear, clean, program launching and tracking"
/*········· ··········· ´·····························´········································*/
#define     P_NAMESAKE  "brontes-akmonides (son of the anvil)"
#define     P_PRONOUNCE "brahn·tees ahk·moh·nee·dais"
#define     P_HERITAGE  "thunderer, one of the original three cyclops, blacksmith to gods"
#define     P_BRIEFLY   "blacksmith to the gods"
#define     P_IMAGERY   "massive, brutish, immortal giant with a single round eye"
#define     P_REASON    "brontes is a blacksmith, launching and catching like an anvil"
/*········· ··········· ´·····························´········································*/
#define     P_ONELINE   P_NAMESAKE " " P_SUBJECT
#define     P_FORMAL    P_NAMESAKE " " P_BRIEFLY
/*········· ··········· ´·····························´········································*/
#define     P_BASENAME  "yEXEC"
#define     P_HOMEDIR   "/home/system/yEXEC.program_launching"
#define     P_FULLNAME  "/usr/local/lib64/libyEXEC"
#define     P_SUFFIX    "···"
#define     P_CONTENT   "···"
/*········· ··········· ´·····························´········································*/
#define     P_SYSTEM    "gnu/linux   (powerful, ubiquitous, technical, and hackable)"
#define     P_LANGUAGE  "ansi-c      (wicked, limitless, universal, and everlasting)"
#define     P_COMPILER  "gcc 5.3.0"
#define     P_CODESIZE  "small       (appoximately 1,000 slocl)"
/*········· ··········· ´·····························´········································*/
#define     P_DEPSTDC   "stdio,stdlib,string,math,stdarg,errno,error,time"
#define     P_DEPPOSIX  "unistd,sys/stat,sys/wait,sys/types,sys/resource,termios,sys/mount,fcntl,dirent"
#define     P_DEPSECURE "pwd,grp,shadow"
#define     P_DEPEXTEND ""
#define     P_DEPCORE   "yLOG,yURG,ySTR,yENV"
#define     P_DEPVIKEY  "´"
#define     P_DEPGRAPH  "´"
#define     P_DEPOTHER  "yREGEX"
#define     P_DEPSOLO   "yDLST_solo,yCOLOR_solo,yEXEC_solo"
#define     P_DEPALIEN  "´"
/*········· ··········· ´·····························´········································*/
#define     P_AUTHOR    "heatherlyrobert"
#define     P_CREATED   "2011-05"
/*········· ··········· ´·····························´········································*/
#define     P_VERMAJOR  "1.--, improvements for next generation tools"
#define     P_VERMINOR  "1.3-, supporting charybdis and scripting"
#define     P_VERNUM    "1.3l"
#define     P_VERTXT    "minor debugging changes to help tracing theia"
/*········· ··········· ´·····························´········································*/
#define     P_PRIORITY  "direct, simple, brief, vigorous, and lucid (h.w. fowler)"
#define     P_PRINCIPAL "[grow a set] and build your wings on the way down (r. bradbury)"
#define     P_REMINDER  "there are many better options, but i *own* every byte of this one"
/*········· ··········· ´·····························´········································*/
/*--------- 12345678901 ´123456789-123456789-123456789-123456789-123456789-123456789-123456789-*/



/*········´ ´·············headers·´ ´·········································*/
#include    "yEXEC.h"        
/*> #include    "yEXEC_solo.h"                                                        <*/
/*········´ ´···············major·´ ´·········································*/
#include    <stdio.h>               /* printf, scanf                          */
#include    <stdlib.h>              /* exit, system, ...                      */
#include    <sys/unistd.h>          /* fork, execl, getpid, getuid            */
#include    <string.h>              /* strcat, strcpy, strlen, ...            */
#include    <math.h>                /* round                                  */
/*········´ ´·············process·´ ´·········································*/
#include    <sys/wait.h>            /* sigaction, waitpid, wait4              */
/*········´ ´················time·´ ´·········································*/
#include    <time.h>                /* time, localtime, strftime, ...         */
#include    <sys/types.h>
#include    <sys/resource.h>
#include    <sys/time.h>            /* gettimeofday                           */
/*········´ ´·········filesystems·´ ´·········································*/
#include    <sys/mount.h>           /* mount                                  */
#include    <fcntl.h>               /* open                                   */
#include    <sys/stat.h>            /* fstat, umask                           */
#include    <dirent.h>
/*········´ ´···············users·´ ´·········································*/
#include    <unistd.h>              /* stat(),crpyt()                         */
#include    <pwd.h>                 /* getpwuid, getpwnam                     */
#include    <grp.h>                 /* initgroups                             */
#include    <shadow.h>              /* LINIX     password shadow access       */
/*········´ ´···············other·´ ´·········································*/
#include    <errno.h>               /* standard errors                        */
#include    <termios.h>             /* clibc standard terminal control        */
/*········´ ´················core·´ ´·········································*/
#include    <yLOG.h>                /* CUSTOM : heatherly process logging     */
#include    <yURG.h>                /* CUSTOM : heatherly debugging framework */
#include    <ySTR.h>                /* CUSTOM : heatherly string handling     */
#include    <yENV.h>
#include    <yCONV.h>               /* HEATHERLY : human-accessable numbers   */
/*········´ ´················solo·´ ´·········································*/
#include    <yCOLOR_solo.h>         /* CUSTOM : heatherly color constants     */
#include    <yDLST_solo.h>          /* CUSTOM : heatherly list constants      */
#include    <yREGEX.h>              /* CUSTOM : heatherly regular expressions */
/*········´ ´················DONE·´ ´·········································*/



/*········´ ´············typedefs·´ ´·········································*/
typedef     struct passwd           tPASSWD;
typedef     struct group            tGROUP;
typedef     struct tm               tTIME;
typedef     struct timespec         tTSPEC;
typedef     struct dirent           tDIRENT;
typedef     struct sigaction        tSIGACT;
typedef     struct stat             tSTAT;
typedef     struct termios          tTERMIOS;
typedef     struct rusage           tRUSE;
typedef     unsigned long long      ullong;
/*········´ ´················DONE·´ ´·········································*/


#define  YEXEC_STDSIG   "/tmp/signal.log"
#define  YEXEC_UNIT     "/tmp/signal_unit.log"
#define  YEXEC_LOCAL    "/tmp/signal_local.log"



#define     SIMPLIFIER     /**/
#define     FACTCHECK      /**/

#define          SUCCESS          0
#define          NOT_READY       -1
#define          FAILED          -2
#define          SKIPPING        -3

typedef struct cLOCAL tLOCAL;
struct cLOCAL {
   /*---(overall)-----------*/
   char      status;
   char      full  [LEN_RECD];
   /*---(parsing)-----------*/
   char      recd  [LEN_RECD];
};
extern  tLOCAL its;



extern char   g_runas;
extern char   g_runmode;
extern char   g_runfile     [LEN_PATH];
extern char   g_norun;
extern char   s_terse     [LEN_HUND];
extern char   s_fancy     [LEN_FULL];

typedef struct cEXEC tEXEC;
typedef struct cPROC tPROC;
typedef struct cTIE  tTIE;
typedef struct cLIB  tLIB;

extern char     unit_answer [LEN_RECD];


/*===[[ yEXEC_base.c ]]=======================================================*/
/*········´ ´···············debug·´ ´·········································*/
char*       yEXEC_version           (void);
/*········´ ´···········unit-test·´ ´·········································*/
char*       yexec_base__unit        (char *a_question);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_data.c ]]=======================================================*/
/*········´ ´··············single·´ ´·········································*/
char        yexec_data__pubname     (int a_rpid, char a_unit, char r_public [LEN_TITLE]);
char        yexec_data__cmdline     (int a_rpid, char a_unit, char r_cmdline [LEN_RECD]);
char        yexec_data__environ     (int a_rpid, char a_unit, long *r_window, char r_tty [LEN_LABEL], char r_theia_bg [LEN_TERSE], char r_theia_fg [LEN_SHORT]);
char        yexec_data__ppid        (int a_rpid, char a_unit, char *r_state, int *r_ppid);
char        yEXEC_proc_data         (int a_rpid, char r_public [LEN_TITLE], char r_cmdline [LEN_RECD], long *r_winid, char r_tty [LEN_LABEL], char r_theia_bg [LEN_TERSE], char r_theia_fg [LEN_SHORT], char *r_state, int *r_ppid);
/*········´ ´···············eterm·´ ´·········································*/
char        yexec_proc__eterm       (int a_rpid, char a_unit, int *r_uid, char r_home [LEN_PATH], char r_pwd [LEN_PATH], char *r_cabbr, char r_cname [LEN_TERSE], char *r_stype, char r_shex [LEN_TERSE], char *r_rows, char *r_cols);
char        yEXEC_proc_eterm        (int a_rpid, int *r_uid, char r_home [LEN_PATH], char r_pwd [LEN_PATH], char *r_cabbr, char r_cname [LEN_TERSE], char *r_stype, char r_shex [LEN_TERSE], char *r_rows, char *r_cols);
char        yEXEC_find_my_eterm     (int a_rpid, int *a_eterm);
char        yexec_find_child        (int a_rpid, char a_pubname [LEN_TITLE], char a_cmdline [LEN_RECD], char a_state, int a_ppid);
char        yEXEC_find_eterm_use    (int a_rpid, char *r_lvl, int *r_upid, char r_pubname [LEN_TITLE], char r_cmdline [LEN_RECD], int *r_bash);
/*········´ ´·············walking·´ ´·········································*/
char        yexec_data__open        (void);
char        yexec_data__close       (void);
char        yEXEC_data_filter       (int a_rpid, char a_pubname [LEN_TITLE], int a_ppid, void *f_callback);
char        yEXEC_data_windows      (void *f_callback);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_fifo.c ]]=======================================================*/
/*········´ ´···········existance·´ ´·········································*/
char        yexec_fifo__verify      (char a_force, char a_name [LEN_PATH]);
char        yEXEC_fifo_create       (char a_name [LEN_PATH]);
/*········´ ´·················use·´ ´·········································*/
char        yexec_fifo__open        (char a_name [LEN_PATH]);
char        yexec_fifo__close       (void);
char        yEXEC_fifo_nolisten     (void);
char        yexec_fifo__listener    (char a_recd [LEN_RECD]);
int         yEXEC_fifo_listen       (char a_name [LEN_HUND], char r_recd [LEN_RECD]);
char        yEXEC_fifo_destroy      (char a_name [LEN_PATH]);
char        yEXEC_fifo_speak        (char a_name [LEN_PATH], char a_recd [LEN_RECD]);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_flags.c ]]======================================================*/
/*········´ ´·············details·´ ´·········································*/
char        yEXEC_dur_in_sec        (char a_text [LEN_TERSE], int *r_dur);
char        yexec_min_in_msec       (int a_dur, char a_min, int a_floor, llong *r_mindur);
char        yexec_max_in_msec       (int a_dur, char a_max, int a_mindur, llong *r_maxdur);
/*········´ ´·············parsing·´ ´·········································*/
char        yexec__findflag         (char a_cat, char a_val, char *r_real);
char        yEXEC_flags_more        (int a_dur, int a_floor, char a_flags [LEN_LABEL], char *r_value, char *r_track, char *r_rolling, char *r_strict, char *r_min, llong *r_mindur, char *r_max, llong *r_maxdur, char *r_remedy, char *r_flex, char *r_throttle, char *r_cpu, char *r_disk, char *r_net);
char        yEXEC_flags_feedback    (char r_terse [LEN_HUND], char r_fancy [LEN_FULL]);
char        yEXEC_flags             (int a_dur, int a_floor, char a_flags [LEN_LABEL], char *r_value, char *r_track, char *r_rolling, char *r_strict, char *r_min, llong *r_mindur, char *r_max, llong *r_maxdur, char *r_remedy);
/*········´ ´···············usage·´ ´·········································*/
char        yEXEC_controls          (void);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_heart.c ]]======================================================*/
/*········´ ´·············details·´ ´·········································*/
char        yexec_heart_reset       (void);
char        yexec__heartbeat        (char a_type, int a_rpid, long a_now, short a_update, char a_suffix [LEN_DESC], char a_file [LEN_PATH], char r_heartbeat [LEN_HUND]);
/*········´ ´·············drivers·´ ´·········································*/
char        yEXEC_heartbeat         (int a_rpid, long a_now, char a_suffix [LEN_DESC], char a_file [LEN_PATH], char r_heartbeat [LEN_HUND]);
char        yEXEC_heartquiet        (int a_rpid, long a_now, char *a_suffix, char *a_file, char r_heartbeat [LEN_HUND]);
char        yEXEC_heartlong         (int a_rpid, long a_now, short a_update, char a_suffix [LEN_DESC], char *a_file, char r_heartbeat [LEN_HUND]);
char        yEXEC_heartbeat_check   (char a_file [LEN_PATH], char r_heartbeat [LEN_HUND]);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_proc.c ]]=======================================================*/
/*········´ ´·············support·´ ´·········································*/
char        yexec_unpoint           (char *a_ptr []);
char        yexec_arg               (char a_cmd [LEN_RECD]);
char        yexec_env               (char a_cmd [LEN_RECD]);
/*········´ ´·············details·´ ´·········································*/
char        yexec__command          (void);
char        yexec__setpath          (char a_path);
char        yexec__onpath           (void);
char        yexec__validate         (char a_title [LEN_LABEL], char a_user [LEN_USER], char a_cmd [LEN_RECD], char a_shell, char a_path, char a_output [LEN_RECD]);
int         yexec__fork             (char a_title [LEN_LABEL], char a_fork);
char        yexec__environ          (FILE *a_file, char a_user [LEN_USER], char a_fork, FILE *a_out);
/*········´ ´·············execute·´ ´·········································*/
char        yEXEC_runable           (char a_title [LEN_LABEL], char a_user [LEN_USER], char a_cmd [LEN_RECD], char a_path);
int         yEXEC_full              (char a_title [LEN_LABEL], char a_user [LEN_USER], char a_cmd [LEN_RECD], char a_shell, char a_path, char a_fork, char a_output [LEN_RECD]);
int         yEXEC_run               (char a_title [LEN_LABEL], char a_user [LEN_USER], char a_cmd [LEN_RECD]);
int         yEXEC_tight             (char a_title [LEN_LABEL], char a_user [LEN_USER], char a_cmd [LEN_RECD]);
int         yEXEC_quick             (char a_cmd [LEN_RECD]);
/*········´ ´··············verify·´ ´·········································*/
char        yEXEC_verify            (char a_title [LEN_LABEL], int a_rpid, int *a_rc2, float *a_csec);
char        yEXEC_check             (int a_rpid);
char        yEXEC_timing            (int a_rpid, char a_strict, int a_max, int a_dur, int a_grace, int a_peers);
char        yEXEC_detail            (char a_rc, int a_rc2, char a_desc [LEN_DESC]);
/*········´ ´··············locate·´ ´·········································*/
char        yexec_duplicate         (char a_func [LEN_TITLE], char a_name [LEN_TITLE], int a_mypid, int *r_rpid);
char        yEXEC_find              (char a_name [LEN_LABEL], int *r_rpid);
char        yEXEC_duplicate         (char a_name [LEN_LABEL], int a_mypid, int *r_rpid);
/*········´ ´·················???·´ ´·········································*/
char        yEXEC_cpu_main          (long *a_utime, long *a_stime, long *a_idle);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_self.c ]]=======================================================*/
/*········´ ´··············myself·´ ´·········································*/
char        yEXEC_whoami            (int *r_pid, int *r_ppid, int *r_uid, int *r_euid, char *r_root, char r_user [LEN_USER], char a_wheel, int *r_gid, int *r_egid, char r_group [LEN_USER]);
/*········´ ´··············daemon·´ ´·········································*/
int         yexec__foad             (void);
char        yEXEC_daemon            (int a_logger, int *a_rpid);
/*········´ ´············progname·´ ´·········································*/
char        yEXEC_maxname           (int a_argc, char *a_argv [], int *a_max);
char        yEXEC_rename            (char *a_mem, char a_name [LEN_HUND], int a_max);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_sign.c ]]=======================================================*/
/*········´ ´···········terminate·´ ´·········································*/
void        yexec__done             (int a_signal, siginfo_t *a_info, char *a_name, char *a_desc);
void        yexec__comm             (int a_signal, siginfo_t *a_info, void *a_nada);
char        yEXEC_term              (const char *a_func, const int a_exit);
/*········´ ´··············signal·´ ´·········································*/
char        yexec__signal           (char a_terse [LEN_TERSE], char a_desc [LEN_DESC], int a_signal, char a_action);
char        yexec__ignored          (char a_terse [LEN_TERSE], char a_desc [LEN_DESC], int a_signal);
char        yexec__default          (char a_terse [LEN_TERSE], char a_desc [LEN_DESC], int a_signal);
char        yexec__trapped          (char a_terse [LEN_TERSE], char a_desc [LEN_DESC], int a_signal);
char        yEXEC_signal            (char a_tough, char a_inter, char a_child, void *a_signaler, char a_output [LEN_RECD]);
char        yEXEC_sighard           (void);
char        yEXEC_sigsoft           (void);
/*········´ ´················DONE·´ ´·········································*/



char*       yexec_base__unit        (char *a_question);
char*       yexec_spec__unit        (char *a_question, char *a_text);
char*       yexec_proc__unit        (char *a_question, int a_num);
char        yexec_proc__unit_read   (char a_type, char *a_info);
char*       yexec_tty__unit         (char *a_question);



#endif
/*============================----end-of-source---============================*/
