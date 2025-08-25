//---------------------------------------------------------------------------
#include <vcl.h>
#include <math.h>
#include <math.hpp>
#pragma hdrstop
//---------------------------------------------------------------------------
#include "TreeLib.h"
#include "Main.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
//-----------------------------Point-----------------------------------------
//---------------------------------------------------------------------------
fm_Point fmPoint(double x,double y)
{
	fm_Point p;
    p.x = x;
    p.y = y;
    return p;
}
//---------------------------------------------------------------------------
bool fm_IsPointInRect(double x,double y,double x1,double y1,double x2,double y2)
{
	return ((x >= x1) && (x <= x2) && (y >= y1) && (y <= y2));
}
//---------------------------------------------------------------------------
bool fm_Intersect(fm_Point p0,fm_Point kp,fm_Point v0,fm_Point kv,fm_Point p)
{
    double Delta;
    Delta=kp.y*kv.x-kp.x*kv.y;
    if(Delta==0.0)
        return false;
    double tp;
    tp=(-(v0.x-p0.x)*kv.y+(v0.y-p0.y)*kv.x)/Delta;

    p.x=p0.x+tp*kp.x;
    p.y=p0.y+tp*kp.y;
    return true;
}
//---------------------------------------------------------------------------
bool fm_IntersectSegment(fm_Point p1,fm_Point p2,fm_Point v1,fm_Point v2,fm_Point p)
{
    fm_Point Kp,Kv;
    double Lp,Lv;
    fm_PVector(p1,p2,Kp);
    fm_PNormalizeVector(Kp,Lp);
    fm_PVector(v1,v2,Kv);
    fm_PNormalizeVector(Kv,Lv);

    double Delta;
    Delta=Kp.y*Kv.x-Kp.x*Kv.y;
    if(Delta==0.0)
        return false;
    double tp;
    tp=(-(v1.x-p1.x)*Kv.y+(v1.y-p1.y)*Kv.x)/Delta;

    p.x=p1.x+tp*Kp.x;
    p.y=p1.y+tp*Kp.y;

    if((tp>=0)&&(tp<=Lp))
        return true;
    else
        return false;
}
//---------------------------------------------------------------------------
bool fm_IsSegmentIntersect(fm_Point p1,fm_Point p2,fm_Point v1,fm_Point v2)
{
    fm_Point Kp,Kv;
    double Lp,Lv;
    fm_PVector(p1,p2,Kp);
    fm_PNormalizeVector(Kp,Lp);
    if(Lp <= 0.0) return false;
    fm_PVector(v1,v2,Kv);
    fm_PNormalizeVector(Kv,Lv);
    if(Lv <= 0.0) return false;

    double Delta;
    Delta = Kp.y*Kv.x-Kp.x*Kv.y;
    if(Delta == 0.0)  return false;
    double tp,tv;
    tp = (-(v1.x-p1.x)*Kv.y+(v1.y-p1.y)*Kv.x)/Delta;
    tv = (-(v1.x-p1.x)*Kp.y+(v1.y-p1.y)*Kp.x)/Delta;
    return ((tp >= 0) && (tp <= Lp) && (tv >= 0) && (tv <= Lv));
}
//---------------------------------------------------------------------------
bool fm_IsSegmentIntersect(fm_Point p1,fm_Point p2,fm_Point v1,fm_Point v2,double dLineWidth)
{
    fm_Point P11,P12,P21,P22,Kp,Np,V11,V12,V21,V22,Kv,Nv;
    double Lp,Lv,dLw2;
    dLw2 = dLineWidth/2;
    fm_PVector(p1,p2,Kp);
    fm_PNormalizeVector(Kp,Lp);
    if(Lp <= 0.0) return false;
    Np.x = Kp.y;
    Np.y = -Kp.x;

    fm_PVector(v1,v2,Kv);
    fm_PNormalizeVector(Kv,Lv);
    if(Lv <= 0.0) return false;
    Nv.x = Kv.y;
    Nv.y = -Kv.x;

    P11.x = p1.x+dLw2*Np.x;
    P11.y = p1.y+dLw2*Np.y;
    P12.x = p2.x+dLw2*Np.x;
    P12.y = p2.y+dLw2*Np.y;

    P21.x = p1.x-dLw2*Np.x;
    P21.y = p1.y-dLw2*Np.y;
    P22.x = p2.x-dLw2*Np.x;
    P22.y = p2.y-dLw2*Np.y;

    V11.x = v1.x+dLw2*Nv.x;
    V11.y = v1.y+dLw2*Nv.y;
    V12.x = v2.x+dLw2*Nv.x;
    V12.y = v2.y+dLw2*Nv.y;

    V21.x = v1.x-dLw2*Nv.x;
    V21.y = v1.y-dLw2*Nv.y;
    V22.x = v2.x-dLw2*Nv.x;
    V22.y = v2.y-dLw2*Nv.y;

    double Delta;
    Delta = Kp.y*Kv.x-Kp.x*Kv.y;
    if(Delta == 0.0)  return false;
    double tp,tv,tp11,tp12,tp21,tp22,tv11,tv12,tv21,tv22;

    tp11 = (-(V11.x-P11.x)*Kv.y+(V11.y-P11.y)*Kv.x)/Delta;
    tv11 = (-(V11.x-P11.x)*Kp.y+(V11.y-P11.y)*Kp.x)/Delta;

    tp12 = (-(V12.x-P12.x)*Kv.y+(V12.y-P12.y)*Kv.x)/Delta;
    tv12 = (-(V12.x-P12.x)*Kp.y+(V12.y-P12.y)*Kp.x)/Delta;

    tp21 = (-(V21.x-P21.x)*Kv.y+(V21.y-P21.y)*Kv.x)/Delta;
    tv21 = (-(V21.x-P21.x)*Kp.y+(V21.y-P21.y)*Kp.x)/Delta;

    tp22 = (-(V22.x-P22.x)*Kv.y+(V22.y-P22.y)*Kv.x)/Delta;
    tv22 = (-(V22.x-P22.x)*Kp.y+(V22.y-P22.y)*Kp.x)/Delta;

    tp = (-(v1.x-p1.x)*Kv.y+(v1.y-p1.y)*Kv.x)/Delta;
    tv = (-(v1.x-p1.x)*Kp.y+(v1.y-p1.y)*Kp.x)/Delta;

    return (((tp >= 0) && (tp <= Lp)) || ((tv >= 0) && (tv <= Lv)) ||
    		((tp11 >= 0) && (tp11 <= Lp)) || ((tv11 >= 0) && (tv11 <= Lv)) ||
            ((tp12 >= 0) && (tp12 <= Lp)) || ((tv12 >= 0) && (tv12 <= Lv)) ||
            ((tp21 >= 0) && (tp21 <= Lp)) || ((tv21 >= 0) && (tv21 <= Lv)) ||
            ((tp22 >= 0) && (tp22 <= Lp)) || ((tv22 >= 0) && (tv22 <= Lv))
           );
//    return ((tp >= 0) && (tp <= Lp) && (tv >= 0) && (tv <= Lv));
}
//---------------------------------------------------------------------------
void fm_DrawPolygon(TCanvas *pCanvas,fm_Polygon Polygon)
{
	int nPoints = Polygon.size();
    if(nPoints < 1)	return;
	fm_Line Line;
    if(nPoints == 1)
    {
    	Line = Polygon[0];
        pCanvas->MoveTo(Line.P1.x,Line.P1.y);
        pCanvas->LineTo(Line.P2.x,Line.P2.y);
		return;
    }
    TPoint *pPoints = new TPoint[nPoints];
	for(int i=0;i<nPoints;i++)
    {
    	Line = Polygon[i];
        pPoints[i] = Point(Line.P1.x,Line.P1.y);
    }
    pCanvas->Polygon(pPoints,nPoints-1);
    if(pPoints)
    {
		delete[] pPoints;
        pPoints = NULL;
    }
}
//---------------------------------------------------------------------------
//-----------------------------Object----------------------------------------
//---------------------------------------------------------------------------
fm_Object::fm_Object()
{
	Type = otNone;
}
//---------------------------------------------------------------------------
fm_Object::~fm_Object()
{

}
//---------------------------------------------------------------------------
//-----------------------------Leaf------------------------------------------
//---------------------------------------------------------------------------
fm_Leaf::fm_Leaf():fm_Object()
{
	Type = otLeaf;
}
//---------------------------------------------------------------------------
fm_Leaf::~fm_Leaf()
{

}
//---------------------------------------------------------------------------
void fm_Leaf::Update()
{
	fm_Object::Update();
	double H;
    fm_Point Dest2,K,N,P1,P2,P3,P4;
    H = Height;
	Dest.x = Source.x+Width*cos(DegToRad(Angle));
    Dest.y = Source.y+Width*sin(DegToRad(Angle));
	Dest2.x = Dest.x+Width*cos(DegToRad(Angle));
    Dest2.y = Dest.y+Width*sin(DegToRad(Angle));
    K.x = cos(DegToRad(Angle));
    K.y = sin(DegToRad(Angle));
    N.x = K.y;
    N.y = -K.x;
    P1.x = Dest.x+H/2*N.x;
    P1.y = Dest.y+H/2*N.y;
    P2.x = Dest.x-H/2*N.x;
    P2.y = Dest.y-H/2*N.y;
    P3.x = Dest2.x+H/2*N.x;
    P3.y = Dest2.y+H/2*N.y;
    P4.x = Dest2.x-H/2*N.x;
    P4.y = Dest2.y-H/2*N.y;

    fm_Line Line;
    Line.P1 = P1;
    Line.P2 = P3;
    Polygon.push_back(Line);
    Line.P1 = P3;
    Line.P2 = P4;
    Polygon.push_back(Line);
    Line.P1 = P4;
    Line.P2 = P2;
    Polygon.push_back(Line);
    Line.P1 = P2;
    Line.P2 = P1;
    Polygon.push_back(Line);
}
//---------------------------------------------------------------------------
bool fm_Leaf::IsIntersectWithTree(fm_Tree &Tree)
{
	bool bIsIntersectWithTree = false;
    fm_Line Line1,Line2;
	for(UINT i=0;i<Tree.Branchs.size();i++)
    {
    	for(UINT j=0;j<Tree.Branchs[i].Polygon.size();j++)
        {
			Line1 = Tree.Branchs[i].Polygon[j];

            Line2.P1 = Source;
            Line2.P2 = Dest;
            bIsIntersectWithTree = fm_IsSegmentIntersect(Line1.P1,Line1.P2,Line2.P1,Line2.P2);
            if(bIsIntersectWithTree)
            {
                return bIsIntersectWithTree;
            }

            for(UINT k=0;k<Polygon.size();k++)
            {
                Line2 = Polygon[k];
                bIsIntersectWithTree = fm_IsSegmentIntersect(Line1.P1,Line1.P2,Line2.P1,Line2.P2);
                if(bIsIntersectWithTree)
                {
                    return bIsIntersectWithTree;
                }
            }
        }
    }

	for(UINT i=0;i<Tree.Lives.size();i++)
    {
    	for(UINT j=0;j<Tree.Lives[i].Polygon.size();j++)
        {
			Line1 = Tree.Lives[i].Polygon[j];

            Line2.P1 = Source;
            Line2.P2 = Dest;
            bIsIntersectWithTree = fm_IsSegmentIntersect(Line1.P1,Line1.P2,Line2.P1,Line2.P2);
            if(bIsIntersectWithTree)
            {
                return bIsIntersectWithTree;
            }

            for(UINT k=0;k<Polygon.size();k++)
            {
                Line2 = Polygon[k];
                bIsIntersectWithTree = fm_IsSegmentIntersect(Line1.P1,Line1.P2,Line2.P1,Line2.P2);
                if(bIsIntersectWithTree)
                {
                    return bIsIntersectWithTree;
                }
            }
        }
    }
    return bIsIntersectWithTree;
}
//---------------------------------------------------------------------------
void fm_Leaf::Draw(TCanvas *pCanvas)
{
	fm_Object::Draw(pCanvas);
    pCanvas->Pen->Width = 1;
	pCanvas->Pen->Color = clGreen;
	pCanvas->Brush->Style = bsSolid;
	pCanvas->Brush->Color = clGreen;
    pCanvas->MoveTo(Source.x,Source.y);
    pCanvas->LineTo(Dest.x,Dest.y);

    pCanvas->Pen->Width = 1;
    pCanvas->Pen->Color = clLime;
	pCanvas->Brush->Style = bsSolid;
	pCanvas->Brush->Color = clGreen;
    pCanvas->Brush->Bitmap = FormMain->LeafBrush->Picture->Bitmap;
    fm_DrawPolygon(pCanvas,Polygon);
}
//---------------------------------------------------------------------------
//-----------------------------Branch----------------------------------------
//---------------------------------------------------------------------------
fm_Branch::fm_Branch():fm_Object()
{
	Type = otBranch;
}
//---------------------------------------------------------------------------
fm_Branch::~fm_Branch()
{

}
//---------------------------------------------------------------------------
void fm_Branch::Update()
{
	fm_Object::Update();
    Dest.x = Source.x+Width*cos(DegToRad(Angle));
    Dest.y = Source.y+Width*sin(DegToRad(Angle));

    fm_Line Line;
    Line.P1 = fmPoint(Source.x,Source.y);
    Line.P2 = fmPoint(Dest.x,Dest.y);
    Polygon.push_back(Line);
}
//---------------------------------------------------------------------------
bool fm_Branch::IsIntersectWithTree(fm_Tree &Tree)
{
	bool bIsIntersectWithTree = false;
    fm_Line Line1,Line2;
	for(UINT i=0;i<Tree.Branchs.size();i++)
    {
    	for(UINT j=0;j<Tree.Branchs[i].Polygon.size();j++)
        {
			Line1 = Tree.Branchs[i].Polygon[j];

            Line2.P1 = Source;
            Line2.P2 = Dest;
            bIsIntersectWithTree = fm_IsSegmentIntersect(Line1.P1,Line1.P2,Line2.P1,Line2.P2);
            if(bIsIntersectWithTree)
            {
                return bIsIntersectWithTree;
            }

            for(UINT k=0;k<Polygon.size();k++)
            {
                Line2 = Polygon[k];
                bIsIntersectWithTree = fm_IsSegmentIntersect(Line1.P1,Line1.P2,Line2.P1,Line2.P2);
                if(bIsIntersectWithTree)
                {
                    return bIsIntersectWithTree;
                }
            }
        }
    }

	for(UINT i=0;i<Tree.Lives.size();i++)
    {
    	for(UINT j=0;j<Tree.Lives[i].Polygon.size();j++)
        {
			Line1 = Tree.Lives[i].Polygon[j];

            Line2.P1 = Source;
            Line2.P2 = Dest;
            bIsIntersectWithTree = fm_IsSegmentIntersect(Line1.P1,Line1.P2,Line2.P1,Line2.P2);
            if(bIsIntersectWithTree)
            {
                return bIsIntersectWithTree;
            }

            for(UINT k=0;k<Polygon.size();k++)
            {
                Line2 = Polygon[k];
                bIsIntersectWithTree = fm_IsSegmentIntersect(Line1.P1,Line1.P2,Line2.P1,Line2.P2);
                if(bIsIntersectWithTree)
                {
                    return bIsIntersectWithTree;
                }
            }
        }
    }
    return bIsIntersectWithTree;
}
//---------------------------------------------------------------------------
void fm_Branch::Draw(TCanvas *pCanvas)
{
	fm_Object::Draw(pCanvas);
    pCanvas->Pen->Width = 1;
	pCanvas->Pen->Color = (TColor)(0x001E5791);
	pCanvas->Brush->Style = bsSolid;
	pCanvas->Brush->Color = (TColor)(0x001E5791);
    fm_DrawPolygon(pCanvas,Polygon);
/*
    int r = 3;
    pCanvas->Pen->Width = 1;
	pCanvas->Pen->Color = clBlue;
	pCanvas->Brush->Color = clBlue;
	pCanvas->Brush->Style = bsClear;
    pCanvas->Ellipse(Dest.x-r,Dest.y-r,Dest.x+r,Dest.y+r);
*/
}
//---------------------------------------------------------------------------
//-----------------------------Tree------------------------------------------
//---------------------------------------------------------------------------
fm_Tree::fm_Tree()
{

}
//---------------------------------------------------------------------------
fm_Tree::~fm_Tree()
{

}
//---------------------------------------------------------------------------
void fm_Tree::Update()
{
	for(UINT i=0;i<Branchs.size();i++)
    {
    	Branchs[i].Update();
    }
	for(UINT i=0;i<Lives.size();i++)
    {
    	Lives[i].Update();
    }
}
//---------------------------------------------------------------------------
void fm_Tree::Draw(TCanvas *pCanvas)
{
	for(UINT i=0;i<Branchs.size();i++)
    {
    	Branchs[i].Draw(pCanvas);
    }
	for(UINT i=0;i<Lives.size();i++)
    {
    	Lives[i].Draw(pCanvas);
    }
}
//---------------------------------------------------------------------------

