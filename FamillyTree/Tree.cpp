//---------------------------------------------------------------------------
#include <vcl.h>
#include <math.h>
#include <math.hpp>
#pragma hdrstop

#include "Tree.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "CSPIN"
#pragma resource "*.dfm"
TFormTree *FormTree;
//---------------------------------------------------------------------------
__fastcall TFormTree::TFormTree(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::FormCreate(TObject *Sender)
{
	LabelFont->Caption = LabelFont->Font->Name;

    pBitmap = new Graphics::TBitmap();
	pJPEG = new TJPEGImage();
	pJPEG->LoadFromFile(ChangeFileExt(Application->ExeName,".jpg"));
	Image->Picture->Bitmap->Assign(pJPEG);
}
//---------------------------------------------------------------------------

void __fastcall TFormTree::FormDestroy(TObject *Sender)
{
    if(pJPEG)
    {
		delete pJPEG;
        pJPEG = NULL;
    }
	if(pBitmap)
    {
		delete pBitmap;
        pBitmap = NULL;
    }
}
//---------------------------------------------------------------------------
static TCanvas *s_pCanvas;
static double s_dY = -20;
//---------------------------------------------------------------------------
void __fastcall TFormTree::ClearImage(TCanvas *pCanvas,TColor color)
{
	pCanvas->Brush->Style = bsSolid;
	pCanvas->Brush->Color = color;
    pCanvas->Pen->Color = color;
    pCanvas->FillRect(Rect(0,0,w,h));
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::RedrawBackground(TCanvas *pCanvas)
{
    pCanvas->Draw(0,0,pJPEG);
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::DrawText(double x,double y,AnsiString strText)
{
	s_pCanvas->Brush->Style = bsClear;
    s_pCanvas->Font->Assign(LabelFont->Font);
    s_pCanvas->TextOut(x,h-y+s_dY,strText);
}
//---------------------------------------------------------------------------
static bool s_bIsTreatedLine;
VOID CALLBACK IsTreatedLineProc(int x,int y,LPARAM lpData)
{
	TColor BkColor = FormTree->pBitmap->Canvas->Pixels[x][y];
    if(BkColor == clBlack)
    {
	    s_bIsTreatedLine = true;
    }
}
//---------------------------------------------------------------------------
bool __fastcall TFormTree::IsTreatedLine(double x1,double y1,double x2,double y2)
{
	s_bIsTreatedLine = false;
	LineDDA(x1,h-y1+s_dY,x2,h-y2+s_dY,(LINEDDAPROC)IsTreatedLineProc,0);
    return s_bIsTreatedLine;
}
//---------------------------------------------------------------------------
VOID CALLBACK SetTreatedLineProc(int x,int y,LPARAM lpData)
{
/*
	FormTree->pBitmap->Canvas->Pixels[x][y] = clBlack;
	FormTree->pBitmap->Canvas->Pixels[x+1][y] = clBlack;
	FormTree->pBitmap->Canvas->Pixels[x+1][y+1] = clBlack;
	FormTree->pBitmap->Canvas->Pixels[x][y+1] = clBlack;
	FormTree->pBitmap->Canvas->Pixels[x-1][y+1] = clBlack;
	FormTree->pBitmap->Canvas->Pixels[x-1][y] = clBlack;
	FormTree->pBitmap->Canvas->Pixels[x-1][y-1] = clBlack;
	FormTree->pBitmap->Canvas->Pixels[x][y-1] = clBlack;
	FormTree->pBitmap->Canvas->Pixels[x+1][y-1] = clBlack;
*/

	int r = int(lpData)/2+3;
	FormTree->pBitmap->Canvas->Pen->Width = 1;
    FormTree->pBitmap->Canvas->Pen->Color = clBlack;
    FormTree->pBitmap->Canvas->Brush->Style = bsSolid;
    FormTree->pBitmap->Canvas->Brush->Color = clBlack;		    	
	FormTree->pBitmap->Canvas->Ellipse(x-r,y-r,x+r,y+r);

//	s_pCanvas->Pixels[x][y] = clBlack;
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::SetTreatedLine(double x1,double y1,double x2,double y2,int Width)
{
	LineDDA(x1,h-y1+s_dY,x2,h-y2+s_dY,(LINEDDAPROC)SetTreatedLineProc,Width);
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::DrawLine(double x1,double y1,double x2,double y2)
{
	TBrush *pBrush = new TBrush();
	pBrush->Bitmap = ImageBrush->Picture->Bitmap;

	LOGBRUSH lb;
    HPEN hPen,hPenOld;
    lb.lbStyle = BS_HATCHED;
    lb.lbColor = s_pCanvas->Pen->Color;
    lb.lbHatch = HS_DIAGCROSS;
	// Load Previous Brush Settings
    GetObject(pBrush->Handle,sizeof(LOGBRUSH),&lb);
    hPen = ExtCreatePen(PS_GEOMETRIC,s_pCanvas->Pen->Width,&lb,0,NULL);
    hPenOld = SelectObject(s_pCanvas->Handle,hPen);

	s_pCanvas->MoveTo(x1,h-y1+s_dY);
    s_pCanvas->LineTo(x2,h-y2+s_dY);

    SelectObject(s_pCanvas->Handle,hPenOld);
    DeleteObject(hPen);

    if(pBrush)
    {
		delete pBrush;
        pBrush = NULL;
    }
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::DrawEllipse(double x1,double y1,double x2,double y2)
{
	s_pCanvas->Ellipse(x1,h-y1+s_dY,x2,h-y2+s_dY);
}
//---------------------------------------------------------------------------
bool __fastcall TFormTree::IsTreatedPixel(double x,double y)
{
//	TColor BkColor = pBitmap->Canvas->Pixels[x][h-y+s_dY];
	TColor BkColor = s_pCanvas->Pixels[x][h-y+s_dY];
    if(BkColor != clWhite)	return true;
    return false;
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::SetTreatedPixel(double x,double y)
{
	pBitmap->Canvas->Pixels[x][h-y+s_dY] = clBlack;
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::DrawText(double x,double y,double Angle,AnsiString strText)
{
	int nAngle = Angle;
	s_pCanvas->Brush->Style = bsClear;
    s_pCanvas->Font->Assign(LabelFont->Font);

	HFONT hfnt, hfntPrev;
	// Allocate memory for a LOGFONT structure.
	PLOGFONT plf = (PLOGFONT)LocalAlloc(LPTR,sizeof(LOGFONT));
	// Load Previous Font Settings
    GetObject(s_pCanvas->Font->Handle,sizeof(LOGFONT),plf);

	// Rotate Text
    plf->lfEscapement = nAngle*10;
    hfnt = CreateFontIndirect(plf);
    hfntPrev = SelectObject(s_pCanvas->Handle, hfnt);
    TextOut(s_pCanvas->Handle,x,h-y+s_dY,strText.c_str(),strText.Length());
    SelectObject(s_pCanvas->Handle,hfntPrev);
    DeleteObject(hfnt);

	// Free the memory allocated for the LOGFONT structure.
	LocalFree((LOCALHANDLE)plf);
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::DrawLeaf(double x,double y,double Angle,double Length)
{
//	if(IsTreatedPixel(x,y))	return;

    double r = Length/2;
    if(r < 10)	r = 10;
    if(r > 20)	r = 20;
    s_pCanvas->Pen->Width = 1;
    s_pCanvas->Pen->Color = clLime;
	s_pCanvas->Brush->Style = bsSolid;
	s_pCanvas->Brush->Color = clGreen;
//	s_pCanvas->Brush->Color = (TColor)RGB(random(256),random(256),random(256));
    DrawEllipse(x-r,y-r,x+r,y+r);
    SetTreatedPixel(x,y);

//    DrawText(x,y,Angle,"Úáí");
//    DrawText(x-r,y-r,"Úáí");
//    DrawText(x-r,y+r,"Úáí");
    DrawText(x-r/2,y+r,"Úáí");

//    Application->ProcessMessages();
//    ShowMessage("OK");
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::BuildTree(double x,double y,double Angle,double Length)
{
    double S = 0.5;
	if(Length <= 20)
    {
    	//DrawLeaf(x,y,Angle,Length);
		return;
    }
    else
    {
    	double X,Y,W;
    	s_pCanvas->Pen->Color = (TColor)(0x001E5791);
        W = S*S*S*Length;
        if(W < 1)	W = 1;
    	s_pCanvas->Pen->Width = W;
    	s_pCanvas->Pen->Width = 1;
        X = x+Length*cos(DegToRad(Angle));
        Y = y+Length*sin(DegToRad(Angle));
        if(!IsTreatedLine(x,y,X,Y))
        {
	        DrawLine(x,y,X,Y);
            SetTreatedLine(x,y,X,Y,W);
        }
        else
        {

        }
		Application->ProcessMessages();

        int nChildrens = 7;//random(7);
        double ts,te,T,t0;
        if(bStop || (nChildrens < 1))
        {
    		//DrawLeaf(X,Y,Angle,Length);
        	return;
        }

        if(nChildrens == 1)
        {
        	BuildTree(X,Y,Angle,Length*S);
            return;
        }
        else
        {
	        t0 = 60;
        }
        ts = Angle-t0;
        te = Angle+t0;
        T = te-ts;
        double dt = T/(nChildrens-1);
//        for(int t=ts;t<=te;t+=dt)
//        {
//        	BuildTree(X,Y,t,Length*S);
//        }
//        for(int i=0;i<nChildrens;i++)
//        {
//        	double t = ts+i*dt;
//        	BuildTree(X,Y,t,Length*S);
//        }
		int nCh = nChildrens/2;
        double t;
		if(nChildrens % 2 == 0)
        {
        	for(int i=nCh;i>=0;i--)
            {
                t = ts+i*dt;
                BuildTree(X,Y,t,Length*S);
            }
        	for(int i=nCh+1;i<nChildrens;i++)
            {
                t = ts+i*dt;
                BuildTree(X,Y,t,Length*S);
            }
        }
        else
        {
        	t = ts+nCh*dt;
        	BuildTree(X,Y,t,Length*S);
        	for(int i=nCh-1;i>=0;i--)
            {
                t = ts+i*dt;
                BuildTree(X,Y,t,Length*S);
            }
        	for(int i=nCh+1;i<nChildrens;i++)
            {
                t = ts+i*dt;
                BuildTree(X,Y,t,Length*S);
            }
        }
    }
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::BuildTree(TCanvas *pCanvas)
{
	w = Image->Picture->Bitmap->Width;
    h = Image->Picture->Bitmap->Height;

    pBitmap->Width = w;
    pBitmap->Height = h;
    ClearImage(pBitmap->Canvas,clWhite);

    s_pCanvas = pCanvas;

    double x,y,Angle,Length;
//    ClearImage(s_pCanvas,clWhite);
    RedrawBackground(s_pCanvas);
    x = w/2;
    y = 10;
    Angle = 90;
    Length = 300;
    bStop = false;
    PanelDisplay->Caption = "Building...";
    BuildTree(x,y,Angle,Length);
    PanelDisplay->Caption = "";
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::SaveAsEMF(AnsiString strFileName)
{
    HDC hDCMeta,NewMeta;
    hDCMeta = CreateEnhMetaFile(NULL,strFileName.c_str(),NULL,"AliSoft FamillyTree Maker V1\0AutoName Graphic\0\0");
    TCanvas *pCanvas = new TCanvas();
	pCanvas->Handle = hDCMeta;
    BuildTree(pCanvas);
    if(pCanvas)
    {
		delete pCanvas;
        pCanvas = NULL;
    }
    NewMeta = CloseEnhMetaFile(hDCMeta);
    DeleteEnhMetaFile(NewMeta);
}
//---------------------------------------------------------------------------
void __fastcall TFormTree::Button1Click(TObject *Sender)
{
    BuildTree(Image->Canvas);
}
//---------------------------------------------------------------------------

void __fastcall TFormTree::FormKeyDown(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
	switch(Key)
    {
     	case VK_ESCAPE:
        {
        	bStop = true;
			break;
        }
    }
}
//---------------------------------------------------------------------------

void __fastcall TFormTree::LabelFontClick(TObject *Sender)
{
    FontDialog->Font->Assign(LabelFont->Font);
	if(!FontDialog->Execute())	return;
    LabelFont->Font->Assign(FontDialog->Font);
    LabelFont->Caption = LabelFont->Font->Name;
}
//---------------------------------------------------------------------------

void __fastcall TFormTree::Button2Click(TObject *Sender)
{
	if(!SavePictureDialog->Execute())	return;
    SaveAsEMF(SavePictureDialog->FileName);
}
//---------------------------------------------------------------------------

