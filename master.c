

char       /*----: set up program urgents/debugging --------------------------*/
yexec__unit_quiet       (void)
{
   yURG_err_none ();
   yURG_msg_none ();
   yexec_heart_reset ();
   return 0;
}

char       /*----: set up program urgents/debugging --------------------------*/
yexec__unit_loud        (void)
{
   yLOGS_begin   ("yEXEC_unit", YLOG_SYS, YLOG_NOISE);
   yURG_by_name     ("yexec", YURG_ON);
   yURG_by_name     ("ystr" , YURG_ON);
   yURG_by_name     ("yurg" , YURG_ON);
   yURG_err_none ();
   yURG_msg_none ();
   DEBUG_YEXEC  yLOG_info     ("yEXEC"     , yEXEC_version   ());
   yexec_heart_reset ();
   return 0;
}

char       /*----: stop logging ----------------------------------------------*/
yexec__unit_end         (void)
{
   /*> yexec_mon__ppurge ();                                                          <*/
   yLOGS_end     ();
   return 0;
}
