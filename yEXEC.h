/*============================[[    beg-code    ]]============================*/
/*········´ ´···············guard·´ ´·········································*/
#ifndef     YEXEC_guard
#define     YEXEC_guard             loaded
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


/*============================----beg-of-source---============================*/
/*===[[ PURPOSE ]]============================================================*

 *   yEXEC is a set of shared functions providing reliable, consisten, and clean
 *   access to program launching and monitoring services.  its purpose is to
 *   take a complex and foundational capability and provide a shared service
 *   that can be tested, maintained, and documented once to avoid migrations.
 *
 *   keeping with the refactoring motto of "DRY: don't repeat yourself", we will
 *   build this code into a single set of shared functions so that we have a
 *   single, unambiguous, authoritative version of the functions.
 *
 *   yEXEC will focus on...
 *      - very solid logging on all functions (noisy and traceable)
 *      - provide execution output on launches
 *      - simple, defensive job launching
 *      - checking for program completion
 *      - finding jobs by name
 *      - daemonizing programs
 *      - normal signal handling
 *
 *   as always, there are many, stable, accepted, existing programs and
 *   utilities built by better programmers that are likely superior in speed,
 *   size, capability, and reliability; BUT, i would not have learned nearly as
 *   much using them, so i follow the adage...
 *
 *   TO TRULY LEARN> do not seek to follow in the footsteps of the men of old;
 *   seek what they sought ~ Matsuo Basho
 *
 *   the underlying idea is to use this build process to learn new programming
 *   capabilities and put additional pressure on me to improve my standards,
 *   maintenance, and coding environment.  just using programs and ideas does
 *   not lead to understanding -- so get messy ;)
 *
 *   any one who wishes to become a good writer [programmer] should endeavour,
 *   before he allows himself to be tempted by the more showy qualities, to be
 *   direct, simple, brief, vigourous, and lucid -- henry watson fowler (1908)
 *
 *   simplicity is prerequisite for reliability and security
 *
 */
/*============================================================================*/



/*········´ ´·············headers·´ ´·········································*/
#include    <ySTR_solo.h>
/*········´ ´·····················´ ´·········································*/



typedef unsigned long long  ullong;
typedef long   long         llong;
typedef const  int          cint;
typedef const  long         clong;
typedef const  char         cchar;

typedef struct passwd    tPASSWD;
typedef struct spwd      tSHADOW;


#define     YEXEC_NONE     ""

#define     YEXEC_SOFT     'n'
#define     YEXEC_HARD     'y'

#define     YEXEC_NO       'n'
#define     YEXEC_WAIT     'w'
#define     YEXEC_YES      'y'

#define     YEXEC_IGNORED  'i'
#define     YEXEC_DEFAULT  'd'
#define     YEXEC_TRAPPED  't'

#define     YEXEC_BASH     'b'
#define     YEXEC_DASH     'd'

#define     YEXEC_TIGHT    't'
#define     YEXEC_FULL     'f'

#define     YEXEC_FORK     'y'
#define     YEXEC_REPLACE  '-'

#define     YEXEC_OVER     'O'
#define     YEXEC_CPU      'C'
#define     YEXEC_DISK     'D'
#define     YEXEC_NET      'N'

#define     YEXEC_GRACEFUL 'g'
#define     YEXEC_VIOLENT  'k'
#define     YEXEC_TILLEND  ']'

#define     YEXEC_UNIT     "/tmp/yEXEC_unit.execution_feedback"

#define     YEXEC_STDALL   'a'
#define     YEXEC_STDOUT   'o'
#define     YEXEC_BLIND    '-'



#define     YEXEC_2USEC    1000000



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





/*===[[ yEXEC_base.c ]]=======================================================*/
/*········´ ´···············debug·´ ´·········································*/
char*       yEXEC_version           (void);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_data.c ]]=======================================================*/
/*········´ ´··············single·´ ´·········································*/
char        yEXEC_proc_data         (int a_rpid, char r_public [LEN_TITLE], char r_cmdline [LEN_RECD], long *r_winid, char r_tty [LEN_LABEL], char r_theia_bg [LEN_TERSE], char r_theia_fg [LEN_SHORT], char *r_state, int *r_ppid);
/*········´ ´···············eterm·´ ´·········································*/
char        yEXEC_proc_eterm        (int a_rpid, int *r_uid, char r_home [LEN_PATH], char r_pwd [LEN_PATH], char *r_cabbr, char r_cname [LEN_TERSE], char *r_stype, char r_shex [LEN_TERSE], char *r_rows, char *r_cols);
char        yEXEC_find_my_eterm     (int a_rpid, int *a_eterm);
char        yEXEC_find_eterm_use    (int a_rpid, char *r_lvl, int *r_upid, char r_pubname [LEN_TITLE], char r_cmdline [LEN_RECD], int *r_bash);
/*········´ ´·············walking·´ ´·········································*/
char        yEXEC_data_filter       (int a_rpid, char a_pubname [LEN_TITLE], int a_ppid, void *f_callback);
char        yEXEC_data_windows      (void *f_callback);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_fifo.c ]]=======================================================*/
/*········´ ´···········existance·´ ´·········································*/
char        yEXEC_fifo_create       (char a_name [LEN_PATH]);
/*········´ ´·················use·´ ´·········································*/
char        yEXEC_fifo_nolisten     (void);
int         yEXEC_fifo_listen       (char a_name [LEN_HUND], char r_recd [LEN_RECD]);
char        yEXEC_fifo_destroy      (char a_name [LEN_PATH]);
char        yEXEC_fifo_speak        (char a_name [LEN_PATH], char a_recd [LEN_RECD]);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_flags.c ]]======================================================*/
/*········´ ´·············details·´ ´·········································*/
char        yEXEC_dur_in_sec        (char a_text [LEN_TERSE], int *r_dur);
/*········´ ´·············parsing·´ ´·········································*/
char        yexec__findflag         (char a_cat, char a_val, char *r_real);
char        yEXEC_flags_more        (int a_dur, int a_floor, char a_flags [LEN_LABEL], char *r_value, char *r_track, char *r_rolling, char *r_strict, char *r_min, llong *r_mindur, char *r_max, llong *r_maxdur, char *r_remedy, char *r_flex, char *r_throttle, char *r_cpu, char *r_disk, char *r_net);
char        yEXEC_flags_feedback    (char r_terse [LEN_HUND], char r_fancy [LEN_FULL]);
char        yEXEC_flags             (int a_dur, int a_floor, char a_flags [LEN_LABEL], char *r_value, char *r_track, char *r_rolling, char *r_strict, char *r_min, llong *r_mindur, char *r_max, llong *r_maxdur, char *r_remedy);
/*········´ ´···············usage·´ ´·········································*/
char        yEXEC_controls          (void);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_heart.c ]]======================================================*/
/*········´ ´·············drivers·´ ´·········································*/
char        yEXEC_heartbeat         (int a_rpid, long a_now, char a_suffix [LEN_DESC], char a_file [LEN_PATH], char r_heartbeat [LEN_HUND]);
char        yEXEC_heartquiet        (int a_rpid, long a_now, char *a_suffix, char *a_file, char r_heartbeat [LEN_HUND]);
char        yEXEC_heartlong         (int a_rpid, long a_now, short a_update, char a_suffix [LEN_DESC], char *a_file, char r_heartbeat [LEN_HUND]);
char        yEXEC_heartbeat_check   (char a_file [LEN_PATH], char r_heartbeat [LEN_HUND]);
/*········´ ´················DONE·´ ´·········································*/



/*===[[ yEXEC_proc.c ]]=======================================================*/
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
char        yEXEC_find              (char a_name [LEN_LABEL], int *r_rpid);
char        yEXEC_duplicate         (char a_name [LEN_LABEL], int a_mypid, int *r_rpid);
char        yEXEC_only_one          (char a_name [LEN_LABEL], int a_mypid, float a_secs, char a_tries);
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
char        yEXEC_term              (const char *a_func, const int a_exit);
/*········´ ´··············signal·´ ´·········································*/
char        yEXEC_signal            (char a_tough, char a_inter, char a_child, void *a_signaler, char a_output [LEN_RECD]);
char        yEXEC_sighard           (void);
char        yEXEC_sigsoft           (void);
/*········´ ´················DONE·´ ´·········································*/



#endif
/*============================----end-of-source---============================*/
