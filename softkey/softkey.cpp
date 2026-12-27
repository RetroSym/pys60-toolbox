/*
 * myapp_softkey.pyd: changes the text of the right softkey of a Python for S60 1.4.5 app.
 *
 *   right(text)    e.g. right(u"Back")
 *
 * PyS60 1.4.5 always writes "Exit" there and has no exit_key_text. Only the text changes: the
 * key still calls appuifw.app.exit_key_handler. Raises RuntimeError(<Symbian error>).
 */
#include <e32std.h>
#include <eikenv.h>
#include <eikaufty.h>
#include <eikbtgpc.h>
#include <avkon.hrh>
#include "Python.h"

// The app's own softkeys: popups and menus put theirs on top and take them away again.
static void RightL(const TDesC& aText)
{
    CEikonEnv* env = CEikonEnv::Static();
    if (!env || !env->AppUiFactory()) User::Leave(KErrNotReady);
    CEikButtonGroupContainer* cba = env->AppUiFactory()->Cba();
    if (!cba) User::Leave(KErrNotReady);
    TInt pos = cba->PositionById(EAknSoftkeyExit);
    if (pos < 0) User::Leave(KErrNotFound);
    cba->SetCommandL(pos, EAknSoftkeyExit, aText);      // same command, so appuifw still sees it
    cba->DrawDeferred();
}

static PyObject* sk_right(PyObject* /*self*/, PyObject* args)
{
    Py_UNICODE* s;
    int n;
    if (!PyArg_ParseTuple(args, "u#", &s, &n)) return NULL;
    TPtrC text((const TUint16*)s, n);
    TRAPD(err, RightL(text));
    if (err) {
        PyObject* v = Py_BuildValue("i", err);
        PyErr_SetObject(PyExc_RuntimeError, v);
        Py_XDECREF(v);
        return NULL;
    }
    Py_INCREF(Py_None);
    return Py_None;
}

static const PyMethodDef sk_methods[] = {
    {"right", (PyCFunction)sk_right, METH_VARARGS, NULL},
    {NULL, NULL, 0, NULL}
};

extern "C" {
DL_EXPORT(void) initmyapp_softkey(void)
{
    Py_InitModule("myapp_softkey", (PyMethodDef*)sk_methods);
}
}
