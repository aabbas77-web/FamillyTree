//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "Main.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "CSPIN"
#pragma resource "*.dfm"
TFormMain *FormMain;
//---------------------------------------------------------------------------
__fastcall TFormMain::TFormMain(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::FormCreate(TObject *Sender)
{
	LabelFont->Caption = LabelFont->Font->Name;

    pBitmap = new Graphics::TBitmap();
	pJPEG = new TJPEGImage();
	pJPEG->LoadFromFile(ChangeFileExt(Application->ExeName,".jpg"));
	Image->Picture->Bitmap->Assign(pJPEG);
}
//---------------------------------------------------------------------------

void __fastcall TFormMain::FormDestroy(TObject *Sender)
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
void __fastcall TFormMain::ClearImage(TCanvas *pCanvas,TColor color)
{
	pCanvas->Brush->Style = bsSolid;
	pCanvas->Brush->Color = color;
    pCanvas->Pen->Color = color;
    pCanvas->FillRect(Rect(0,0,w,h));
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::RedrawBackground(TCanvas *pCanvas)
{
    pCanvas->Draw(0,0,pJPEG);
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::DrawText(double x,double y,AnsiString strText)
{
	s_pCanvas->Brush->Style = bsClear;
    s_pCanvas->Font->Assign(LabelFont->Font);
    s_pCanvas->TextOut(x,h-y+s_dY,strText);
}
//---------------------------------------------------------------------------
static bool s_bIsTreatedLine;
VOID CALLBACK IsTreatedLineProc(int x,int y,LPARAM lpData)
{
	TColor BkColor = FormMain->pBitmap->Canvas->Pixels[x][y];
    if(BkColor == clBlack)
    {
	    s_bIsTreatedLine = true;
    }
}
//---------------------------------------------------------------------------
bool __fastcall TFormMain::IsTreatedLine(double x1,double y1,double x2,double y2)
{
	s_bIsTreatedLine = false;
//	LineDDA(x1,h-y1+s_dY,x2,h-y2+s_dY,(LINEDDAPROC)IsTreatedLineProc,0);
    return s_bIsTreatedLine;
}
//---------------------------------------------------------------------------
static int s_nX1,s_nY1,s_nX2,s_nY2;
VOID CALLBACK SetTreatedLineProc(int x,int y,LPARAM lpData)
{
	int r = int(lpData)/2+3;
    r = 10;
	if((x == s_nX1) && (y == s_nY1))	return;
	if((x == s_nX2) && (y == s_nY2))	return;
    if(fm_IsPointInRect(x,y,s_nX1-r,s_nY1-r,s_nX1+r,s_nY1+r))	return;
//    if(fm_IsPointInRect(x,y,s_nX2-r,s_nY2-r,s_nX2+r,s_nY2+r))	return;

	FormMain->pBitmap->Canvas->Pixels[x][y] = clBlack;
	FormMain->pBitmap->Canvas->Pixels[x+1][y] = clBlack;
	FormMain->pBitmap->Canvas->Pixels[x+1][y+1] = clBlack;
	FormMain->pBitmap->Canvas->Pixels[x][y+1] = clBlack;
	FormMain->pBitmap->Canvas->Pixels[x-1][y+1] = clBlack;
	FormMain->pBitmap->Canvas->Pixels[x-1][y] = clBlack;
	FormMain->pBitmap->Canvas->Pixels[x-1][y-1] = clBlack;
	FormMain->pBitmap->Canvas->Pixels[x][y-1] = clBlack;
	FormMain->pBitmap->Canvas->Pixels[x+1][y-1] = clBlack;

/*
	FormMain->pBitmap->Canvas->Pen->Width = 1;
    FormMain->pBitmap->Canvas->Pen->Color = clBlack;
    FormMain->pBitmap->Canvas->Brush->Style = bsSolid;
    FormMain->pBitmap->Canvas->Brush->Color = clBlack;
	FormMain->pBitmap->Canvas->Ellipse(x-r,y-r,x+r,y+r);
*/
//	s_pCanvas->Pixels[x][y] = clBlack;
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::SetTreatedLine(double x1,double y1,double x2,double y2,int Width)
{
	s_nX1 = x1;
	s_nY1 = h-y1+s_dY;
	s_nX2 = x2;
	s_nY2 = h-y2+s_dY;
	LineDDA(x1,h-y1+s_dY,x2,h-y2+s_dY,(LINEDDAPROC)SetTreatedLineProc,Width);
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::DrawLine(double x1,double y1,double x2,double y2)
{
	TBrush *pBrush = new TBrush();
	pBrush->Bitmap = BranchBrush->Picture->Bitmap;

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
//	s_pCanvas->MoveTo(x1,y1);
//    s_pCanvas->LineTo(x2,y2);

    SelectObject(s_pCanvas->Handle,hPenOld);
    DeleteObject(hPen);

    if(pBrush)
    {
		delete pBrush;
        pBrush = NULL;
    }
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::DrawEllipse(double x1,double y1,double x2,double y2)
{
	s_pCanvas->Ellipse(x1,h-y1+s_dY,x2,h-y2+s_dY);
}
//---------------------------------------------------------------------------
bool __fastcall TFormMain::IsTreatedPixel(double x,double y)
{
	TColor BkColor = pBitmap->Canvas->Pixels[x][h-y+s_dY];
    if(BkColor != clWhite)	return true;
    return false;
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::SetTreatedPixel(double x,double y)
{
	pBitmap->Canvas->Pixels[x][h-y+s_dY] = clBlack;
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::DrawText(double x,double y,double Angle,AnsiString strText)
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
//    TextOut(s_pCanvas->Handle,x,y,strText.c_str(),strText.Length());
    SelectObject(s_pCanvas->Handle,hfntPrev);
    DeleteObject(hfnt);

	// Free the memory allocated for the LOGFONT structure.
	LocalFree((LOCALHANDLE)plf);
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::DrawLeaf(double x,double y,double Angle,double Length)
{
//    DrawText(x,y,Angle,"Úáí");
/*
	y = h-y+s_dY;
    Angle = -Angle;
    
//	if(IsTreatedPixel(x,y))	return;

	double X,Y,H;
    fm_Point K,N,P1,P2,P3,P4;
    H = Length/2;
	X = x+Length*cos(DegToRad(Angle));
    Y = y+Length*sin(DegToRad(Angle));
    K.x = cos(DegToRad(Angle));
    K.y = sin(DegToRad(Angle));
    N.x = K.y;
    N.y = -K.x;
    P1.x = x+H/2*N.x;
    P1.y = y+H/2*N.y;
    P2.x = x-H/2*N.x;
    P2.y = y-H/2*N.y;
    P3.x = X+H/2*N.x;
    P3.y = Y+H/2*N.y;
    P4.x = X-H/2*N.x;
    P4.y = Y-H/2*N.y;
    
    s_pCanvas->Pen->Width = 1;
    s_pCanvas->Pen->Color = clLime;
	s_pCanvas->Brush->Style = bsSolid;
	s_pCanvas->Brush->Color = clGreen;
    s_pCanvas->MoveTo(P1.x,P1.y);
    s_pCanvas->LineTo(P3.x,P3.y);
    s_pCanvas->LineTo(P4.x,P4.y);
    s_pCanvas->LineTo(P2.x,P2.y);
    s_pCanvas->LineTo(P1.x,P1.y);
//    DrawLine(P1.x,P1.y,P3.x,P3.y);
//    DrawLine(P3.x,P3.y,P4.x,P4.y);
//    DrawLine(P4.x,P4.y,P2.x,P2.y);
//    DrawLine(P2.x,P2.y,P1.x,P1.y);

    SetTreatedLine(P1.x,P1.y,P3.x,P3.y,1);
    SetTreatedLine(P3.x,P3.y,P4.x,P4.y,1);
    SetTreatedLine(P4.x,P4.y,P2.x,P2.y,1);
    SetTreatedLine(P2.x,P2.y,P1.x,P1.y,1);

    Line.P1 = P1;
    Line.P2 = P3;
    Tree.push_back(Line);
    Line.P1 = P3;
    Line.P2 = P4;
    Tree.push_back(Line);
    Line.P1 = P4;
    Line.P2 = P2;
    Tree.push_back(Line);
    Line.P1 = P2;
    Line.P2 = P1;
    Tree.push_back(Line);

/*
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
*/

//    Application->ProcessMessages();
//    ShowMessage("OK");
}
//---------------------------------------------------------------------------
fm_Branch __fastcall TFormMain::AddBranch(double x,double y,double Angle,double Length)
{
    fm_Branch Branch;
    Branch.Source = fmPoint(x,y);
    Branch.Angle = Angle;
    Branch.Width = Length;
    Branch.Height = Length/2;
    Branch.Update();
    if(!Branch.IsIntersectWithTree(Tree))
    {
	    Branch.Draw(s_pCanvas);
    	Tree.Branchs.push_back(Branch);
    }
    return Branch;
}
//---------------------------------------------------------------------------
fm_Leaf __fastcall TFormMain::AddLeaf(double x,double y,double Angle,double Length)
{
    fm_Leaf Leaf;
    Leaf.Source = fmPoint(x,y);
    Leaf.Angle = Angle;
    Leaf.Width = Length;
    Leaf.Height = Length/2;
    Leaf.Update();
    if(!Leaf.IsIntersectWithTree(Tree))
    {
	    Leaf.Draw(s_pCanvas);
    	Tree.Lives.push_back(Leaf);
    }
    return Leaf;
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::BuildTree(double x,double y,double Angle,double Length)
{
    double S = 0.5;
    double dL = 10;
    if(Length*S <= dL)
    {
    	fm_Leaf Leaf;
		Leaf = AddLeaf(x,y,Angle,Length);
        return;
    }
    fm_Branch Branch;
	Branch = AddBranch(x,y,Angle,Length);
    Application->ProcessMessages();

    int nChildrens = 5;//random(7);
    double ts,te,T,t0;
    if(bStop || (nChildrens < 1))
    {
    	fm_Leaf Leaf;
		Leaf = AddLeaf(x,y,Angle,Length);
        return;
    }
    if(nChildrens == 1)
    {
        BuildTree(Branch.Dest.x,Branch.Dest.y,Angle,Length*S);
        return;
    }
    t0 = 60;
    ts = Angle-t0;
    te = Angle+t0;
    T = te-ts;
    double dt = T/(nChildrens-1);
    int nCh = nChildrens/2;
    double t;
    if(nChildrens % 2 == 0)
    {
        for(int i=nCh;i>=0;i--)
        {
            t = ts+i*dt;
            BuildTree(Branch.Dest.x,Branch.Dest.y,t,Length*S);
        }
        for(int i=nCh+1;i<nChildrens;i++)
        {
            t = ts+i*dt;
            BuildTree(Branch.Dest.x,Branch.Dest.y,t,Length*S);
        }
    }
    else
    {
        t = ts+nCh*dt;
        BuildTree(Branch.Dest.x,Branch.Dest.y,t,Length*S);
        for(int i=nCh-1;i>=0;i--)
        {
            t = ts+i*dt;
            BuildTree(Branch.Dest.x,Branch.Dest.y,t,Length*S);
        }
        for(int i=nCh+1;i<nChildrens;i++)
        {
            t = ts+i*dt;
            BuildTree(Branch.Dest.x,Branch.Dest.y,t,Length*S);
        }
    }
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::BuildTree(TCanvas *pCanvas)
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
    Length = 275;
    bStop = false;
    PanelDisplay->Caption = "Building...";
    BuildTree(x,y,Angle,Length);
    PanelDisplay->Caption = "";
    pBitmap->SaveToFile("c:\\test.bmp");
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::SaveAsEMF(AnsiString strFileName)
{
    HDC hDCMeta,NewMeta;
    hDCMeta = CreateEnhMetaFile(NULL,strFileName.c_str(),NULL,"AliSoft FamillyTree Maker V1\0AutoName Graphic\0\0");
    TCanvas *pCanvas = new TCanvas();
	pCanvas->Handle = hDCMeta;
    BuildTree(pCanvas);
    Tree.Update();
    Tree.Draw(pCanvas);
    if(pCanvas)
    {
		delete pCanvas;
        pCanvas = NULL;
    }
    NewMeta = CloseEnhMetaFile(hDCMeta);
    DeleteEnhMetaFile(NewMeta);
}
//---------------------------------------------------------------------------
void __fastcall TFormMain::Button1Click(TObject *Sender)
{
    BuildTree(Image->Canvas);

    RedrawBackground(Image->Canvas);
    Tree.Update();
    Tree.Draw(Image->Canvas);
}
//---------------------------------------------------------------------------

void __fastcall TFormMain::FormKeyDown(TObject *Sender, WORD &Key,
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

void __fastcall TFormMain::LabelFontClick(TObject *Sender)
{
    FontDialog->Font->Assign(LabelFont->Font);
	if(!FontDialog->Execute())	return;
    LabelFont->Font->Assign(FontDialog->Font);
    LabelFont->Caption = LabelFont->Font->Name;
}
//---------------------------------------------------------------------------

void __fastcall TFormMain::Button2Click(TObject *Sender)
{
	if(!SavePictureDialog->Execute())	return;
    SaveAsEMF(SavePictureDialog->FileName);
}
//---------------------------------------------------------------------------

