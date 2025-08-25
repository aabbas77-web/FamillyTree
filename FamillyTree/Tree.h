//---------------------------------------------------------------------------

#ifndef TreeH
#define TreeH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
#include <ExtCtrls.hpp>
#include <Dialogs.hpp>
#include "CSPIN.h"
#include <ExtDlgs.hpp>
#include <Graphics.hpp>
#include <jpeg.hpp>
//---------------------------------------------------------------------------
class TFormTree : public TForm
{
__published:	// IDE-managed Components
	TPanel *PanelDisplay;
	TStatusBar *StatusBar1;
	TScrollBox *ScrollBox;
	TImage *Image;
	TButton *Button1;
	TLabel *LabelFont;
	TFontDialog *FontDialog;
	TSavePictureDialog *SavePictureDialog;
	TButton *Button2;
	TImage *ImageBrush;
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall FormKeyDown(TObject *Sender, WORD &Key,
          TShiftState Shift);
	void __fastcall LabelFontClick(TObject *Sender);
	void __fastcall FormCreate(TObject *Sender);
	void __fastcall FormDestroy(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TFormTree(TComponent* Owner);
	void __fastcall ClearImage(TCanvas *pCanvas,TColor color);
	void __fastcall RedrawBackground(TCanvas *pCanvas);
	void __fastcall DrawText(double x,double y,AnsiString strText);
	void __fastcall DrawText(double x,double y,double Angle,AnsiString strText);
	bool __fastcall IsTreatedLine(double x1,double y1,double x2,double y2);
	void __fastcall SetTreatedLine(double x1,double y1,double x2,double y2,int Width);
	void __fastcall DrawLine(double x1,double y1,double x2,double y2);
	void __fastcall DrawEllipse(double x1,double y1,double x2,double y2);
	void __fastcall SetTreatedPixel(double x,double y);
	bool __fastcall IsTreatedPixel(double x,double y);
	void __fastcall DrawLeaf(double x,double y,double Angle,double Length);
	void __fastcall BuildTree(double x,double y,double Angle,double Length);
	void __fastcall BuildTree(TCanvas *pCanvas);
	void __fastcall SaveAsEMF(AnsiString strFileName);
	Graphics::TBitmap *pBitmap;
	TJPEGImage *pJPEG;
    int w,h;
    bool bStop;
};
//---------------------------------------------------------------------------
extern PACKAGE TFormTree *FormTree;
//---------------------------------------------------------------------------
#endif
