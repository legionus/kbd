# Modifier-aware CSI variant of the function and navigation keys.
#
# This is an overlay for the keys defined in linux-keys-bare.inc.  It
# rebinds the function keys (F1-F12) and the navigation keys (Home, End,
# Insert, Delete, PageUp, PageDown) to the Csi_* keysyms, which produce
# standard CSI sequences and let the kernel encode the canonical modifier
# state (Shift, Control, Alt) into the emitted sequence.
#
# This requires a kernel console with KT_CSI support and matching terminfo
# (such as TERM=linux-csi from ncurses 6.6-20261128+ or
# contrib/kbd-terminfo-fixup) because F1-F12 emit \e[11~ through \e[24~
# with modifier parameters.  linux-keys-bare.inc selects this overlay via
# include-if feature (KT_CSI) when the KT_CSI feature is enabled.
#

#
# Function keys F1-F12.
#
# The plain entry selects the CSI sequence; the kernel adds the canonical
# modifier parameter at runtime. The shift and control entries are set
# explicitly to override the legacy F13-F36 bindings from linux-keys-bare.inc
# while Alt and Control+Alt are left untouched so that console switching keeps
# working.
#
plain   keycode  59 = Csi_F1
shift   keycode  59 = Csi_F1
control keycode  59 = Csi_F1
plain   keycode  60 = Csi_F2
shift   keycode  60 = Csi_F2
control keycode  60 = Csi_F2
plain   keycode  61 = Csi_F3
shift   keycode  61 = Csi_F3
control keycode  61 = Csi_F3
plain   keycode  62 = Csi_F4
shift   keycode  62 = Csi_F4
control keycode  62 = Csi_F4
plain   keycode  63 = Csi_F5
shift   keycode  63 = Csi_F5
control keycode  63 = Csi_F5
plain   keycode  64 = Csi_F6
shift   keycode  64 = Csi_F6
control keycode  64 = Csi_F6
plain   keycode  65 = Csi_F7
shift   keycode  65 = Csi_F7
control keycode  65 = Csi_F7
plain   keycode  66 = Csi_F8
shift   keycode  66 = Csi_F8
control keycode  66 = Csi_F8
plain   keycode  67 = Csi_F9
shift   keycode  67 = Csi_F9
control keycode  67 = Csi_F9
plain   keycode  68 = Csi_F10
shift   keycode  68 = Csi_F10
control keycode  68 = Csi_F10
plain   keycode  87 = Csi_F11
shift   keycode  87 = Csi_F11
control keycode  87 = Csi_F11
plain   keycode  88 = Csi_F12
shift   keycode  88 = Csi_F12
control keycode  88 = Csi_F12

#
# Navigation keys.
#
# Bind Csi_* across all active modifier tables (replacing the constant-key
# Insert/Home/PageUp/Remove/End/PageDown definitions from linux-keys-bare.inc)
# and restore the console scroll and reboot actions.
#
keycode 110 = Csi_Insert
keycode 102 = Csi_Home
keycode 104 = Csi_PgUp
keycode 111 = Csi_Delete
keycode 107 = Csi_End
keycode 109 = Csi_PgDn
shift keycode 104 = Scroll_Backward
shift keycode 109 = Scroll_Forward
control alt keycode 111 = Boot
