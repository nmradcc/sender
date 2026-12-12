/*****************************************************************************
 *
 * DESCRIPTION:
 *
 *	args.h	-	Public defines for command line and cfg file
 *				processing routines.
 *
 *****************************************************************************/

#ifndef ARGS_H_DECLARED
#define ARGS_H_DECLARED

#include "send.h"
#if defined(_MSC_VER)
#include <direct.h>
#include <stdlib.h>
#ifndef MAXPATH
#define MAXPATH _MAX_PATH
#endif
#ifndef MAXDRIVE
#define MAXDRIVE _MAX_DRIVE
#endif
#ifndef MAXDIR
#define MAXDIR _MAX_DIR
#endif
#ifndef MAXFILE
#define MAXFILE _MAX_FNAME
#endif
#ifndef MAXEXT
#define MAXEXT _MAX_EXT
#endif
#else
#include <dir.h>
#endif
#include <stdio.h>

const int	MAXROOT				= MAXFILE + MAXEXT - 1;	// Max command size.
const int	MAX_MCU_PORT		= 64;					// Max MCU port name size.
const u_short	DEF_LOCO_ADDR	= 3;					// Default LOCO address.
const u_short	DEF_FUNC_ADDR	= 3;  					// Default FUNC addr.
const u_short	DEF_ACC_ADDR  	= 1;  					// Default ACC addr.
const u_short	DEF_SIG_ADDR  	= 1;  					// Default SIG addr.
const u_int	MAX_EXTRA_PREAMBLE	= 8;					// Max extra preamble bits.
const u_int MAX_EXTRA_TRG       = 5;                    // Max extra trig pkts.
const BYTE DEF_FUNC_MASK        = 0x10;                 // Default function mask.
const BYTE FUNC_MASK_MAX        = 0x1F;                 // Valid function bits.
const u_int LOG_MASK_MAX        = 0x1F;                 // Maximum LOG mask.
const u_int LOG_FILE_BIT        = 0x01;                 // Write the log file.
const u_int LOG_PACKET_COMMAND_BIT = 0x02;              // Log command activity.
const u_int LOG_PACKET_DATA_BIT    = 0x04;              // Log packet data.
const u_int LOG_IO_BIT          = 0x08;                 // Log IO data.
const u_int LOG_NO_ABORT_BIT    = 0x10;                 // Don't abort on errors.
const BYTE FUNC_F1_MASK         = 0x01;                 // F1/AUX1.
const BYTE FUNC_F2_MASK         = 0x02;                 // F2/AUX2.
const BYTE FUNC_F3_MASK         = 0x04;                 // F3/AUX3.
const BYTE FUNC_F4_MASK         = 0x08;                 // F4/AUX4.
const BYTE FUNC_F0_MASK         = 0x10;                 // F0/lamp.
const Bits_t	DEF_TESTS_MASK	=	(~0L & 0x003FFFFFUL);	// Default test mask; bits 22-31 are reserved and kept clear.
// Default clock mask; bit 17 (out-of-spec negative test) is opt-in, bits 18-31 are reserved.
const Bits_t	DEF_CLOCKS_MASK	=	(~0L & 0x00001CE7UL)
							  & ~0x00000008 		// No min + 2.
							  & ~0x00000010 		// No min + 1.
							  & ~0x00000100 		// No max - 2.
							  & ~0x00000200;		// No max - 1.
/*
 *	Args_obj object.
 */
class Args_obj
{
  public:
	/* Method section */
	Args_obj( void );

	~Args_obj();

	/* Simple get methods */
	const char	*get_key_help( void ) const
				{ return ( m_key_help ); }
	const char	*get_cmd_name( void ) const
				{ return ( m_cmd_name ); }
	const char	*get_cfg_path( void ) const
				{ return ( m_cfg_path ); }
	FILE		*get_cfg_fp( void ) const
				{ return ( m_cfg_fp ); }
	u_short		get_decoder_address( void ) const
				{ return ( m_decoder_address ); }
	Dec_types  	get_decoder_type( void ) const
				{ return ( m_decoder_type ); }
	bool	   	get_fragment_flag( void ) const
				{ return ( m_fragment_flag ); }
	bool	   	get_rep_flag( void ) const
				{ return ( m_rep_flag ); }
	Bits_t	 	get_run_mask( void ) const
				{ return ( m_run_mask ); }
	Bits_t		get_clk_mask( void ) const
				{ return ( m_clk_mask ); }
	bool	   	get_manual_flag( void ) const
				{ return ( m_manual_flag ); }
	u_int	   	get_extra_preamble( void ) const
				{ return ( m_extra_preamble ); }
	bool	  	get_trig_rev( void ) const
				{ return ( m_trig_rev ); }
	u_int	   	get_fill_msec( void ) const
				{ return ( m_fill_msec ); }
	u_int	   	get_test_repeats( void ) const
				{ return ( m_test_repeats ); }
	u_int		get_log_mask( void ) const
				{ return ( m_log_mask ); }
	bool			get_simulation_mode( void ) const
				{ return ( m_simulation_mode ); }
	bool	  		get_mcu_bypass_tst( void ) const
				{ return ( m_mcu_bypass_tst ); }
	bool	  		get_reduce_passcnt( void ) const
				{ return ( m_reduce_passcnt ); }
	bool	  		get_non_interactive( void ) const
				{ return ( m_non_interactive ); }
	bool			get_external_booster( void ) const
				{ return ( m_external_booster ); }
	bool	  	get_ambig_addr_same( void ) const
				{ return ( m_ambig_addr_same ); }
	BYTE	   	get_aspect_preset( void ) const
				{ return ( m_aspect_preset ); }
	BYTE	   	get_aspect_trigger( void ) const
				{ return ( m_aspect_trigger ); }
	bool	  	get_lamp_rear( void ) const
				{ return ( m_lamp_rear ); }
	BYTE	   	get_func_mask( void ) const
				{ return ( m_func_mask ); }
    BYTE        get_acc_pair( void ) const
                { return ( ( m_acc_pre + 1 ) / 2 ); }
    BYTE		get_acc_pre( void ) const
                { return ( m_acc_pre ); }
    BYTE		get_acc_trg( void ) const
                { return ( m_acc_pre - 1 ); }
    u_int	   	get_extra_trg( void ) const
                { return ( m_extra_trg ); }
	const char	*get_mcu_port( void ) const
				{ return ( m_mcu_port ); }
	u_int		get_mcu_baud( void ) const
				{ return ( m_mcu_baud ); }


	void		usage( FILE *ofp = stderr );
	Rslt_t		get_args(	int			argc,
							char		**argv );

  protected:
	/* Data section */
	char					m_cmd_name[MAXROOT];	// Command name.
	char					m_cfg_path[MAXPATH];	// cfg file path name.
	FILE					*m_cfg_fp;			// cfg file pointer.
	u_short	  				m_decoder_address;   	// Decoder address.
	bool					m_address_set;		// Address was set by user.
	Dec_types				m_decoder_type;	  	// Decoder type.
	bool					m_fragment_flag;	 	// Test all fragments.
	bool					m_rep_flag;		 	// Repeat decoder tests.
	Bits_t					m_run_mask;	 		// Tests to run.
	Bits_t					m_clk_mask;			// Clocks to try.
	bool					m_manual_flag;		// Run tests manually.
	u_int					m_extra_preamble;		// Extra margin test preambles.
	bool					m_trig_rev;			// Use reverse as trigger cmd.
	u_int					m_fill_msec;			// Fill time (msec).
	u_int					m_test_repeats;		// Number of times to do tests.
	u_int					m_log_mask;			// LOG mode: 0..3.
	bool					m_simulation_mode;	// Run without an MCU backend.
	bool				    m_mcu_bypass_tst;	// If true, skip MCU self tests.
	bool				    m_reduce_passcnt;	// If true, use reduced pass count.
	bool				    m_non_interactive;	// If true, skip all prompts.
	bool					m_external_booster;	// Enable external booster output.
	bool					m_ambig_addr_same;		// If true, use same address.
    BYTE					m_aspect_preset;		// Sig decoder aspect preset.
    BYTE					m_aspect_trigger;		// Sig decoder aspect trigger.
    bool					m_lamp_rear;		// Use rear lamp.
    BYTE					m_func_mask;			// Function group bit mask.
    BYTE                    m_acc_pre;			// Acc. out preset (1,3,5,7);
	u_int					m_extra_trg;		    // Extra Ames tst trig packets.	
	char					m_mcu_port[MAX_MCU_PORT]; // MCU COM port name.
	u_int					m_mcu_baud;		// MCU serial baud rate.
	const char 				*m_key_help;			// Keyboard commands help msg.

	/* Method section */
	Rslt_t		argscan(	int			argc,
							char		**argv );
	Rslt_t		cfgopen(	const char	*cmdpath,
							const char	*inifile,
							const char	*inienv );
	Rslt_t		cfgscan(	void );
	Rslt_t		zcmd(		const char	*str );
	char		*get_str(	char		*istr,
							char		*&ostr_ptr );
};

/*
 *	Global Args_obj for sender args.
 */
extern Args_obj		Args;

#endif /* ARGS_H_DECLARED */
