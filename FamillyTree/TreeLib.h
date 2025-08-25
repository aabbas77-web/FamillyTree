//---------------------------------------------------------------------------
#ifndef TreeLibH
#define TreeLibH
//---------------------------------------------------------------------------
#include <vector.h>
//---------------------------------------------------------------------------
//---------------------Usefull Defines---------------------------------------
//---------------------------------------------------------------------------
#define  fm_PDistance2(p1,p2)      (double((p2).x-(p1).x)*double((p2).x-(p1).x)+double((p2).y-(p1).y)*double((p2).y-(p1).y))
#define  fm_PDistance(p1,p2)       (sqrt(fm_PDistance2((p1),(p2))))

#define  fm_PVector(p1,p2,v)       (v).x=(p2).x-(p1).x;    \
                                    (v).y=(p2).y-(p1).y;
#define  fm_PVectorXY(x0,y0,v)     (v).x=(x0), (v).y=(y0)
#define  fm_PZeroVector(v)         (v).x=0.0, (v).y=0.0
#define  fm_PVectorEqual(v1,v2)    (((v1).x==(v2).x) && ((v1).y == (v2).y))
#define  fm_PAddVector(v1,v2,v)    (v).x=(v1).x+(v2).x, (v).y=(v1).y+(v2).y
#define  fm_PSubVector(v1,v2,v)    (v).x=(v1).x-(v2).x, (v).y=(v1).y-(v2).y
#define  fm_PCrossVector(v1,v2)    (double((v1).x*(v2).y)-double((v1).y*(v2).x))
#define  fm_PDotVector(v1,v2)      (double((v1).x*(v2).x)+double((v1).y*(v2).y))
#define  fm_PScaleVector(v,s)      (v).x*=(s), (v).y*=(s)
#define  fm_PNormalizeVector(v,n)  ((n)=sqrt(fm_PDotVector((v),(v))), \
								     (n)?((v).x/=n, (v).y/=n):0.0)
#define  fm_PLenVector(v)          (sqrt(fm_PDotVector((v),(v))))
#define  fm_PAvgVector(v1,v2,v)    (v).x=((v1).x+(v2).x)*0.5, (v).y=((v1).y+(v2).y)*0.5
//---------------------------------------------------------------------------
const double c_dLineWidth = 2.0;
//---------------------------------------------------------------------------
struct fm_Point
{
	double x,y;
};
//---------------------------------------------------------------------------
struct fm_Line
{
	fm_Point P1,P2;
};
//---------------------------------------------------------------------------
typedef vector<fm_Line,allocator<fm_Line> > fm_Polygon;
//---------------------------------------------------------------------------
typedef enum{otNone=0,otBranch,otLeaf} fm_ObjectType; 
//---------------------------------------------------------------------------
class fm_Tree;
//---------------------------------------------------------------------------
class fm_Object
{
private:
public:
	fm_Object();
    ~fm_Object();
    fm_Object(const fm_Object &Object)
    {
		Type = Object.Type;
	    Angle = Object.Angle;
        Width = Object.Width;
        Height = Object.Height;
	    Source = Object.Source;
        Dest = Object.Dest;
        Polygon.clear();
        copy(Object.Polygon.begin(),Object.Polygon.end(),back_inserter(Polygon));
    }
    fm_Object &operator =(const fm_Object &Object)
    {
		Type = Object.Type;
	    Angle = Object.Angle;
        Width = Object.Width;
        Height = Object.Height;
	    Source = Object.Source;
        Dest = Object.Dest;
        Polygon.clear();
        copy(Object.Polygon.begin(),Object.Polygon.end(),back_inserter(Polygon));
        return *this;
    }
    virtual void Update(){};
    virtual void Draw(TCanvas *pCanvas){};
    double Angle,Width,Height;
	fm_ObjectType Type;    
    fm_Polygon Polygon;
    fm_Point Source,Dest;
};
//---------------------------------------------------------------------------
class fm_Leaf : public fm_Object
{
private:
public:
	fm_Leaf();
    ~fm_Leaf();
    fm_Leaf(const fm_Leaf &Leaf):fm_Object(Leaf)
    {
		Type = Leaf.Type;
	    Angle = Leaf.Angle;
        Width = Leaf.Width;
        Height = Leaf.Height;
	    Source = Leaf.Source;
        Dest = Leaf.Dest;
        Polygon.clear();
        copy(Leaf.Polygon.begin(),Leaf.Polygon.end(),back_inserter(Polygon));
    }
    fm_Leaf &operator =(const fm_Leaf &Leaf)
    {
		Type = Leaf.Type;
	    Angle = Leaf.Angle;
        Width = Leaf.Width;
        Height = Leaf.Height;
	    Source = Leaf.Source;
        Dest = Leaf.Dest;
        Polygon.clear();
        copy(Leaf.Polygon.begin(),Leaf.Polygon.end(),back_inserter(Polygon));
        return *this;
    }
    void virtual Update();
	bool IsIntersectWithTree(fm_Tree &Tree);
    void virtual Draw(TCanvas *pCanvas);
};
//---------------------------------------------------------------------------
class fm_Branch : public fm_Object
{
private:
public:
	fm_Branch();
    ~fm_Branch();
    fm_Branch(const fm_Branch &Branch):fm_Object(Branch)
    {
		Type = Branch.Type;
	    Angle = Branch.Angle;
        Width = Branch.Width;
        Height = Branch.Height;
	    Source = Branch.Source;
        Dest = Branch.Dest;
        Polygon.clear();
        copy(Branch.Polygon.begin(),Branch.Polygon.end(),back_inserter(Polygon));
    }
    fm_Branch &operator =(const fm_Branch &Branch)
    {
		Type = Branch.Type;
	    Angle = Branch.Angle;
        Width = Branch.Width;
        Height = Branch.Height;
	    Source = Branch.Source;
        Dest = Branch.Dest;
        Polygon.clear();
        copy(Branch.Polygon.begin(),Branch.Polygon.end(),back_inserter(Polygon));
        return *this;
    }
    void virtual Update();
	bool virtual IsIntersectWithTree(fm_Tree &Tree);
    void virtual Draw(TCanvas *pCanvas);
};
//---------------------------------------------------------------------------
class fm_Tree
{
private:
public:
	fm_Tree();
    ~fm_Tree();
    void Update();
    void Draw(TCanvas *pCanvas);
    vector<fm_Branch,allocator<fm_Branch> > Branchs;
    vector<fm_Leaf,allocator<fm_Leaf> > Lives;
};
//---------------------------------------------------------------------------
fm_Point fmPoint(double x,double y);
bool fm_Intersect(fm_Point p0,fm_Point kp,fm_Point v0,fm_Point kv,fm_Point p);
bool fm_IntersectSegment(fm_Point p1,fm_Point p2,fm_Point v1,fm_Point v2,fm_Point p);
bool fm_IsSegmentIntersect(fm_Point p1,fm_Point p2,fm_Point v1,fm_Point v2);
bool fm_IsSegmentIntersect(fm_Point p1,fm_Point p2,fm_Point v1,fm_Point v2,double dLineWidth);
bool fm_IsPointInRect(double x,double y,double x1,double y1,double x2,double y2);
void fm_DrawPolygon(TCanvas *pCanvas,fm_Polygon Polygon);
//---------------------------------------------------------------------------
#endif
