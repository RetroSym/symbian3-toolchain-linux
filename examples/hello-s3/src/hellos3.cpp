// Shows whether code from the new compiler runs: each line prints ok or FAIL on the screen.
#include <eikstart.h>
#include <aknapp.h>
#include <akndoc.h>
#include <aknappui.h>
#include <coecntrl.h>
#include <avkon.hrh>
#include <eikenv.h>

const TUid KUidHello = { 0xE7A3D519 };

static void LeaveL(TInt aCode)
    {
    CleanupStack::PushL(HBufC8::NewL(64)); // the leave has to free this
    User::Leave(aCode);
    }

class CHelloView : public CCoeControl
    {
public:
    void ConstructL(const TRect& aRect)
        {
        CreateWindowL();
        SetRect(aRect);
        volatile TInt code = -4321;
        TRAPD(err, LeaveL(code));
        iTrapOk = (err == -4321);
        volatile TReal a = 1.5, b = 0.25;
        iFloatOk = (a / b == 6.0) && (TInt(a * 10.0) == 15);
        volatile TInt64 big = MAKE_TINT64(0x12, 0x34567890);
        iInt64Ok = (big / 1000 * 1000 + big % 1000 == big) && (big / 1000 == I64LIT(78187493));
        ActivateL();
        }
private:
    void Line(CWindowGc& aGc, const TDesC& aName, TBool aOk, TInt& aY) const
        {
        TBuf<64> text(aName);
        text.Append(aOk ? _L(": ok") : _L(": FAIL"));
        aGc.DrawText(text, TPoint(10, aY));
        aY += 40;
        }
    void Draw(const TRect&) const
        {
        CWindowGc& gc = SystemGc();
        gc.Clear(Rect());
        gc.UseFont(iEikonEnv->NormalFont());
        TInt y = 40;
        Line(gc, _L("Symbian^3 app"), ETrue, y);
        Line(gc, _L("Leave/TRAP"), iTrapOk, y);
        Line(gc, _L("Float"), iFloatOk, y);
        Line(gc, _L("64-bit"), iInt64Ok, y);
        gc.DiscardFont();
        }
    TBool iTrapOk, iFloatOk, iInt64Ok;
    };

class CHelloUi : public CAknAppUi
    {
    void ConstructL()
        {
        BaseConstructL(EAknEnableSkin);
        iView = new (ELeave) CHelloView;
        iView->ConstructL(ClientRect());
        }
    void HandleCommandL(TInt aCommand)
        {
        if (aCommand == EAknSoftkeyExit || aCommand == EEikCmdExit)
            Exit();
        }
    CHelloView* iView;
public:
    ~CHelloUi() { delete iView; }
    };

class CHelloDoc : public CAknDocument
    {
public:
    CHelloDoc(CEikApplication& aApp) : CAknDocument(aApp) {}
private:
    CEikAppUi* CreateAppUiL() { return new (ELeave) CHelloUi; }
    };

class CHelloApp : public CAknApplication
    {
    TUid AppDllUid() const { return KUidHello; }
    CApaDocument* CreateDocumentL() { return new (ELeave) CHelloDoc(*this); }
    };

static CApaApplication* NewApplication() { return new CHelloApp; }
GLDEF_C TInt E32Main() { return EikStart::RunApplication(NewApplication); }
