// shared/src/gamelib/gameplay/ai/zone.cpp (TU 870, 0x85ffe0..0x860c74, 16 functions).
// Reconstruction by o55-gai-1 (partial).  Path from the assert strings.
//
// An AI zone is either a region (m_regionHandle, region.cpp) or a cylinder given by a bound
// frame, a radius and a height; the setters assert that the zone has no region.
//
// Names with image evidence: SetRadius, SetHeight, SetTranslation (assert function names),
// m_regionHandle (assert text).  The class name is unknown (Unk_Zone).
// The rest (constructors and Set functions 0x85ffe0..0x860260, GetBoundFrame 0x860320, the
// position test 0x860500 and the comparison 0x8609a0) by o55-glib-4: all 16 functions done.
// The frames built by 0xa7b8e0 are made in raw storage (see Unk_ZoneResetFrame).
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/bound-frame.h"
#include "unk/level.h"
#include "unk/region.h"

#define ZONE_FILE "c:/perforce/discbot02/t1ps4final-1.11/shared/src/gamelib/gameplay/ai/zone.cpp"

// Region handle as the zone constructs it (o55-glib-4).  Every zone constructor clears the
// handle first ({name 0, region NULL}, level handle set to NULL through region.cpp's out-of-line
// copy 0x808290), so the original type has an inline default constructor; Unk_RegionHandle
// (unk/region.h) is a POD shared with other TUs, so the constructors live in this file-local
// wrapper [I].  Assignment copies the four members, not the padding [V 0x860160, 0x860260].
struct Unk_ZoneRegionHandle : Unk_RegionHandle
{
    Unk_ZoneRegionHandle()
    {
        m_nameId  = 0;
        m_pRegion = NULL;
        sub_0808290((Unk_LevelHandle*)&m_pLevel, NULL);
    }
    explicit Unk_ZoneRegionHandle(Unk_Region* pRegion)
    {
        m_nameId  = pRegion ? pRegion->m_nameId : 0;
        m_pRegion = pRegion;
        sub_0808290((Unk_LevelHandle*)&m_pLevel, pRegion ? pRegion->m_pLevel : NULL);
    }
    Unk_ZoneRegionHandle& operator=(const Unk_ZoneRegionHandle& o)
    {
        m_nameId  = o.m_nameId;
        m_pRegion = o.m_pRegion;
        m_pLevel  = o.m_pLevel;
        m_levelId = o.m_levelId;
        return *this;
    }
};

// AI zone (0x88 bytes [I]: the constructors write up to +0x87). [V offsets]
struct Unk_Zone
{
    Unk_ZoneRegionHandle m_regionHandle;   // +0x00 [N]
    union {
        // In a union so that the zone constructors decide how the frame is built (copy
        // constructor 0xa7be80, or 0xa7b8e0, never BoundFrame() 0xa7b8a0) [V] (o55-glib-4).
        BoundFrame       m_frame;          // +0x20 [V]
    };
    float            m_radius;         // +0x80 [V] FLT_MAX in the default constructor [I name]
    float            m_height;         // +0x84 [V] 1.0 in the constructors [I name]

    Unk_Zone();                                                    // 0x85ffe0
    Unk_Zone(const BoundFrame& frame, float radius);               // 0x860030
    Unk_Zone(const BoundFrame& frame, float radius, float height); // 0x860090
    explicit Unk_Zone(int32_t nameId);                             // 0x860100
    void       sub_0860160();
    void       sub_0860200(int32_t nameId);
    void       sub_0860260(Unk_Region* pRegion);
    BoundFrame GetBoundFrame() const;                              // 0x860320
    float sub_0860410() const;
    void  SetRadius(float radius);
    void  SetHeight(float height);
    bool  sub_0860500(const Unk_Vec4* pPos, Unk_Vec4* pOut, float f) const;
    void  SetTranslation(const Unk_Vec4& posWs);
    float sub_0860940() const;
    void  sub_0860990();
    bool  sub_08609a0(const Unk_Zone& o, float tol) const;
};

static const float kZoneFltMax = 3.40282347e+38f;   // FLT_MAX [V 0x112f010 / 0x112f014]

// Lanes x, y, z have a finite exponent (w ignored: lane mask 0xa4).
static inline bool Unk_ZoneIsFinite(__m128 v)
{
    const __m128 inf = _mm_castsi128_ps(_mm_set1_epi32(0x7f800000));
    const __m128 e = _mm_and_ps(_mm_permute_ps(v, 0xa4), inf);
    return _mm_movemask_ps(_mm_cmpeq_ps(e, inf)) == 0;
}

// Frame reset used by the Set functions: a 0xa7b8e0 temporary assigned with operator=.
// UNRESOLVED: the original passes a second argument (0) to 0xa7b8e0, which does not read it.
static inline void Unk_ZoneResetFrame(BoundFrame& frame)
{
    alignas(16) char tmp[sizeof(BoundFrame)];
    sub_0a7b8e0((BoundFrame*)tmp);
    frame = *(const BoundFrame*)tmp;
}

// @func 0x0085ffe0 sym=_ZN8Unk_ZoneC2Ev
// Default constructor: no region, identity frame (0xa7b8e0), radius FLT_MAX, height 1.
// UNRESOLVED: the original passes a second argument (0) to 0xa7b8e0, which does not read it.
Unk_Zone::Unk_Zone()
{
    sub_0a7b8e0(&m_frame);
    m_radius = kZoneFltMax;
    m_height = 1.0f;
}

// @func 0x00860030 sym=_ZN8Unk_ZoneC2ERK10BoundFramef
// Cylinder at a frame with the given radius, height 1.
Unk_Zone::Unk_Zone(const BoundFrame& frame, float radius)
    : m_frame(frame), m_radius(radius), m_height(1.0f)
{
}

// @func 0x00860090 sym=_ZN8Unk_ZoneC2ERK10BoundFrameff
// Cylinder at a frame with the given radius and height.
Unk_Zone::Unk_Zone(const BoundFrame& frame, float radius, float height)
    : m_frame(frame), m_radius(radius), m_height(height)
{
}

// @func 0x00860100 sym=_ZN8Unk_ZoneC2Ei
// Region zone by name id: identity frame, radius 0, height 1, then the handle looks the region
// up (sub_08082d0, tail call).  UNRESOLVED: 0xa7b8e0 second argument as above.
Unk_Zone::Unk_Zone(int32_t nameId)
{
    sub_0a7b8e0(&m_frame);
    m_radius = 0.0f;
    m_height = 1.0f;
    m_regionHandle.sub_08082d0(nameId);
}

// @func 0x00860160
// Reset to the default state (identity frame, radius FLT_MAX, height 1, no region).
void Unk_Zone::sub_0860160()
{
    Unk_ZoneResetFrame(m_frame);
    m_radius = kZoneFltMax;
    m_height = 1.0f;
    m_regionHandle = Unk_ZoneRegionHandle();
}

// @func 0x00860200
// Make this a region zone by name id (identity frame, radius 0, height 1).
void Unk_Zone::sub_0860200(int32_t nameId)
{
    Unk_ZoneResetFrame(m_frame);
    m_radius = 0.0f;
    m_height = 1.0f;
    m_regionHandle.sub_08082d0(nameId);
}

// @func 0x00860260
// Make this a zone of the given region (NULL allowed): identity frame, radius 0, height 1, the
// handle takes the region's name id and level.
void Unk_Zone::sub_0860260(Unk_Region* pRegion)
{
    Unk_ZoneResetFrame(m_frame);
    m_radius = 0.0f;
    m_height = 1.0f;
    m_regionHandle = Unk_ZoneRegionHandle(pRegion);
}

// @func 0x00860320
// GetBoundFrame [string-evidence: assert function name].  A region zone: identity frame (or the
// region's spawner frame) moved to the region's centroid (sub_0806870, result unused); else a
// copy of m_frame.  INFERRED: the original builds the region frame in the return slot; here it is
// built in raw storage (0xa7b8e0 is not a C++ constructor of BoundFrame here) and copied out.
BoundFrame Unk_Zone::GetBoundFrame() const
{
    Unk_Region* pRegion = m_regionHandle.sub_0808340();
    if (pRegion) {
        Unk_Vec4 centroid(_mm_setzero_ps());
        sub_0806870(pRegion, &centroid);
        alignas(16) char buf[sizeof(BoundFrame)];
        BoundFrame* pFrame = (BoundFrame*)buf;
        sub_0a7b8e0(pFrame);   // UNRESOLVED: second argument (0) as above
        if (pRegion->m_pSpawner)
            *pFrame = sub_0796fb0(pRegion->m_pSpawner);
        RECON_ASSERT(Unk_ZoneIsFinite(centroid.m), "IsFinite(centroid)", ZONE_FILE, "GetBoundFrame", 0x5c);
        pFrame->sub_0a7c000(centroid);
        return *pFrame;
    }
    return m_frame;
}

// @func 0x00860410
// Height: the region's (sub_0805620) when the zone is a region, else m_height.
float Unk_Zone::sub_0860410() const
{
    Unk_Region* pRegion = m_regionHandle.sub_0808340();
    if (pRegion)
        return sub_0805620(pRegion);
    return m_height;
}

// @func 0x00860440
// Name: DB 'SetRadius' [string-evidence: assert function name].
void Unk_Zone::SetRadius(float radius)
{
    RECON_ASSERT(m_regionHandle.sub_0808340() == NULL, "m_regionHandle.GetTarget() == NULL",
                 ZONE_FILE, "SetRadius", 0x78);
    m_radius = radius;
}

// @func 0x008604a0
// Name: DB 'SetHeight' [string-evidence].
void Unk_Zone::SetHeight(float height)
{
    RECON_ASSERT(m_regionHandle.sub_0808340() == NULL, "m_regionHandle.GetTarget() == NULL",
                 ZONE_FILE, "SetHeight", 0x80);
    m_height = height;
}

// @func 0x00860500
// Position test: always true for an unbounded zone (radius FLT_MAX); *pOut is cleared first when
// given.  A region zone defers to the region (sub_0807b90, radius f).  A cylinder zone: inside
// when the xz distance to the frame is within m_radius and |dy| within m_height; when outside
// and pOut is given, *pOut is the frame position.  GetBoundFrame is inlined three times (the
// frame is rebuilt for each read), as compiled.
bool Unk_Zone::sub_0860500(const Unk_Vec4* pPos, Unk_Vec4* pOut, float f) const
{
    if (m_radius >= kZoneFltMax)
        return true;
    if (pOut)
        *pOut = Unk_Vec4(_mm_setzero_ps());
    if (Unk_Region* pRegion = m_regionHandle.sub_0808340())
        return sub_0807b90(pRegion, pPos, NULL, false, false, pOut, f);

    Locator loc = GetBoundFrame().GetLocatorWs();
    const __m128 pos = pPos->m;
    __m128 d = _mm_sub_ps(pos, loc.m_pos.m);
    d = _mm_mul_ps(d, d);
    const float distSq = _mm_cvtss_f32(_mm_add_ps(UnkV_Splat0(d), UnkV_Splat2(d)));
    if (distSq <= m_radius * m_radius) {
        Locator loc2 = GetBoundFrame().GetLocatorWs();
        const float dy = fabsf(_mm_cvtss_f32(_mm_movehdup_ps(_mm_sub_ps(pos, loc2.m_pos.m))));
        if (dy <= m_height)
            return true;
    }
    if (pOut)
        *pOut = GetBoundFrame().GetLocatorWs().m_pos;
    return false;
}

// @func 0x008608e0
// Name: DB 'SetTranslation' [string-evidence].  Moves the bound frame to a world position.
void Unk_Zone::SetTranslation(const Unk_Vec4& posWs)
{
    RECON_ASSERT(m_regionHandle.sub_0808340() == NULL, "m_regionHandle.GetTarget() == NULL",
                 ZONE_FILE, "SetTranslation", 0xa5);
    m_frame.sub_0a7c000(posWs);
}

// @func 0x00860940
// Radius: the w lane of the region's sphere (sub_0807480) when the zone is a region, else
// m_radius.  The region is fetched twice, as compiled.
float Unk_Zone::sub_0860940() const
{
    if (m_regionHandle.sub_0808340()) {
        Unk_Vec4 sphere = sub_0807480(m_regionHandle.sub_0808340());
        return _mm_cvtss_f32(UnkV_Splat3(sphere.m));
    }
    return m_radius;
}

// @func 0x00860990
// Empty.  UNRESOLVED: which member this is (no direct callers).
void Unk_Zone::sub_0860990()
{
}

// @func 0x008609a0
// Same zone within tol: both unbounded (or neither), same region, radii within tol and frame
// positions within tol (3D distance).  GetBoundFrame inlined for both zones.
bool Unk_Zone::sub_08609a0(const Unk_Zone& o, float tol) const
{
    if (m_radius >= kZoneFltMax || o.m_radius >= kZoneFltMax)
        return (m_radius >= kZoneFltMax) == (o.m_radius >= kZoneFltMax);
    if (m_regionHandle.sub_0808340() != o.m_regionHandle.sub_0808340())
        return false;
    if (fabsf(m_radius - o.m_radius) > tol)
        return false;
    const __m128 a = GetBoundFrame().GetLocatorWs().m_pos.m;
    const __m128 b = o.GetBoundFrame().GetLocatorWs().m_pos.m;
    const __m128 d = _mm_sub_ps(b, a);
    return _mm_cvtss_f32(UnkV_HSum3(_mm_mul_ps(d, d))) <= tol * tol;
}
