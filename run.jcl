//WEGSCDT  JOB (001),'Test ARGUS.C',CLASS=A,MSGCLASS=A
//        EXEC PGM=ARGUS
//STEPLIB   DD DISP=SHR,DSN=WEGSCD.LINKLIB
//SYSOUT    DD SYSOUT=*
//SYSPRINT  DD SYSOUT=*
//SYSIN     DD *
{
  "startup": [
  ],

  "watch": [
    "This is a comment",
    { "trigger": "IGB121", "action": { "reply": "FSIC" } },

    { "trigger": "HASP195 PRT1", "action": "$SPRT1" },

    { "trigger": "HASP195 PRT2", "action": { "command": "$SPRT2" } },

    { "trigger": "HASP195 PRT3", "action": [
	    	{ "command": "$SPRT3" },
		{ "delay": 1 } ,
	    	{ "command": "$PPRT3" },
		{ "delay": "1m" } 
    ]},

    { "trigger": "HASP195 SHUTDOWN", "action": [
	    	"P NJE38",
	    	"P TSO",
		["A", "B", "C"],
		{ "delay": 1 } ,
	    	"Z NET,QUICK",
		{ "command": "$PPRT3" },
		{ "delay": "1m" } 
    ]}

  ]
}
//
