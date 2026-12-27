# The right softkey says what it does: right_key(go_back) shows "Back",
# right_key(quit, u"Exit") shows "Exit". Needs softkey/ built as myapp_softkey.pyd.
import appuifw


def right_key(handler, label=u"Back"):
    appuifw.app.exit_key_handler = handler
    try:
        import myapp_softkey
        myapp_softkey.right(label)
    except:
        pass        # without the module the key still works, it only says Exit
