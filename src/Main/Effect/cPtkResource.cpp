#include "Effect/cPtkResource.hpp"
#include "System/Memory.hpp"
#include "System/cFile.hpp"

#pragma thumb on

// Texture IDs in the order each particle resource uses them. Suffixes are resource indices.
static const u32 sTextures000[] = {199};
static const u32 sTextures001[] = {199};
static const u32 sTextures002[] = {65};
static const u32 sTextures003[] = {135};
static const u32 sTextures004[] = {96, 97, 99};
static const u32 sTextures005[] = {95, 99, 96};
static const u32 sTextures006[] = {190, 99, 96, 95};
static const u32 sTextures007[] = {55, 8, 9, 97, 99};
static const u32 sTextures008[] = {33, 74, 72};
static const u32 sTextures009[] = {135};
static const u32 sTextures010[] = {124, 123, 122, 120, 121};
static const u32 sTextures011[] = {55, 158, 107, 166, 106, 119, 247};
static const u32 sTextures012[] = {38, 36};
static const u32 sTextures013[] = {39, 94};
static const u32 sTextures014[] = {39, 94};
static const u32 sTextures015[] = {25};
static const u32 sTextures016[] = {27};
static const u32 sTextures017[] = {29};
static const u32 sTextures018[] = {104};
static const u32 sTextures019[] = {104, 220};
static const u32 sTextures020[] = {238, 70};
static const u32 sTextures021[] = {17};
static const u32 sTextures022[] = {16};
static const u32 sTextures023[] = {55, 81, 235, 71};
static const u32 sTextures024[] = {55, 235, 70, 199, 224, 43};
static const u32 sTextures025[] = {186, 129};
static const u32 sTextures026[] = {27};
static const u32 sTextures027[] = {186, 129, 27};
static const u32 sTextures028[] = {250};
static const u32 sTextures029[] = {146};
static const u32 sTextures030[] = {202};
static const u32 sTextures031[] = {202, 144};
static const u32 sTextures032[] = {202, 100};
static const u32 sTextures033[] = {210};
static const u32 sTextures034[] = {260};
static const u32 sTextures035[] = {136};
static const u32 sTextures036[] = {33, 72, 74};
static const u32 sTextures037[] = {6};
static const u32 sTextures038[] = {187, 91};
static const u32 sTextures039[] = {40, 36};
static const u32 sTextures040[] = {41, 36};
static const u32 sTextures041[] = {42, 36};
static const u32 sTextures042[] = {188, 159};
static const u32 sTextures043[] = {70, 55, 159, 21, 20};
static const u32 sTextures044[] = {20};
static const u32 sTextures045[] = {20};
static const u32 sTextures046[] = {70, 55, 159, 21, 20};
static const u32 sTextures047[] = {70, 55, 159, 21, 20};
static const u32 sTextures048[] = {20};
static const u32 sTextures049[] = {70, 55, 159, 21, 20};
static const u32 sTextures050[] = {20};
static const u32 sTextures051[] = {70, 55, 159, 21, 20};
static const u32 sTextures052[] = {20};
static const u32 sTextures053[] = {70, 55, 159, 21, 20};
static const u32 sTextures054[] = {20};
static const u32 sTextures055[] = {94, 256, 24, 197, 243, 179, 54, 79};
static const u32 sTextures056[] = {37, 72, 207, 79, 86};
static const u32 sTextures057[] = {31, 32, 205};
static const u32 sTextures058[] = {179, 115};
static const u32 sTextures059[] = {155, 160};
static const u32 sTextures060[] = {147, 160};
static const u32 sTextures061[] = {151, 34, 160};
static const u32 sTextures062[] = {53};
static const u32 sTextures063[] = {186, 129, 27};
static const u32 sTextures064[] = {138, 32};
static const u32 sTextures065[] = {18};
static const u32 sTextures066[] = {234};
static const u32 sTextures067[] = {183};
static const u32 sTextures068[] = {19};
static const u32 sTextures069[] = {206};
static const u32 sTextures070[] = {84, 52};
static const u32 sTextures071[] = {55, 145};
static const u32 sTextures072[] = {95, 93, 200, 98};
static const u32 sTextures073[] = {139, 87, 162};
static const u32 sTextures074[] = {55, 95, 93, 200, 98};
static const u32 sTextures075[] = {162, 242};
static const u32 sTextures076[] = {187, 191, 146, 9};
static const u32 sTextures077[] = {94, 37, 203, 209};
static const u32 sTextures078[] = {258};
static const u32 sTextures079[] = {238, 242, 9};
static const u32 sTextures080[] = {139, 242, 162};
static const u32 sTextures081[] = {237};
static const u32 sTextures082[] = {81};
static const u32 sTextures083[] = {55, 94, 93, 201, 242};
static const u32 sTextures084[] = {72, 73, 147};
static const u32 sTextures085[] = {29, 87, 63, 66};
static const u32 sTextures086[] = {165, 98, 242, 8};
static const u32 sTextures087[] = {65};
static const u32 sTextures088[] = {81, 67, 61, 62};
static const u32 sTextures089[] = {59};
static const u32 sTextures090[] = {81, 181, 70, 101, 45};
static const u32 sTextures091[] = {101};
static const u32 sTextures092[] = {105};
static const u32 sTextures093[] = {103, 181, 101, 70, 102};
static const u32 sTextures094[] = {236, 71, 224, 179, 180};
static const u32 sTextures095[] = {55, 235, 71, 238, 87, 224};
static const u32 sTextures096[] = {148};
static const u32 sTextures097[] = {8, 9, 148, 97};
static const u32 sTextures098[] = {25};
static const u32 sTextures099[] = {191, 243};
static const u32 sTextures100[] = {239, 238, 79};
static const u32 sTextures101[] = {28};
static const u32 sTextures102[] = {29, 146, 116};
static const u32 sTextures103[] = {55, 60};
static const u32 sTextures104[] = {29, 63, 116, 87};
static const u32 sTextures105[] = {150, 238};
static const u32 sTextures106[] = {94, 55, 113, 29, 235, 224, 87, 117, 64};
static const u32 sTextures107[] = {102};
static const u32 sTextures108[] = {102, 220};
static const u32 sTextures109[] = {215};
static const u32 sTextures110[] = {212, 204, 67, 213};
static const u32 sTextures111[] = {204, 214, 213};
static const u32 sTextures112[] = {212, 214, 204, 213};
static const u32 sTextures113[] = {214, 212, 213, 204};
static const u32 sTextures114[] = {169, 168, 170};
static const u32 sTextures115[] = {169, 168, 170};
static const u32 sTextures116[] = {232, 231};
static const u32 sTextures117[] = {103, 181, 209, 221};
static const u32 sTextures118[] = {240, 94};
static const u32 sTextures119[] = {52, 179, 80, 72, 198, 79};
static const u32 sTextures120[] = {165, 99, 242, 9};
static const u32 sTextures121[] = {33, 74, 72};
static const u32 sTextures122[] = {6};
static const u32 sTextures123[] = {72, 73, 179};
static const u32 sTextures124[] = {207};
static const u32 sTextures125[] = {75, 208, 243};
static const u32 sTextures126[] = {29, 139, 87, 64, 66};
static const u32 sTextures127[] = {116, 63, 66, 243, 87};
static const u32 sTextures128[] = {200};
static const u32 sTextures129[] = {229};
static const u32 sTextures130[] = {83};
static const u32 sTextures131[] = {245, 88, 238, 55, 87, 187};
static const u32 sTextures132[] = {81, 8, 13, 9, 11, 67, 99};
static const u32 sTextures133[] = {67, 98, 200};
static const u32 sTextures134[] = {241};
static const u32 sTextures135[] = {91, 108, 124};
static const u32 sTextures136[] = {110, 0, 203};
static const u32 sTextures137[] = {8, 9};
static const u32 sTextures138[] = {25, 146};
static const u32 sTextures139[] = {25, 146};
static const u32 sTextures140[] = {25, 146, 114};
static const u32 sTextures141[] = {48, 179, 37, 242, 86};
static const u32 sTextures142[] = {200};
static const u32 sTextures143[] = {150};
static const u32 sTextures144[] = {192};
static const u32 sTextures145[] = {114, 182};
static const u32 sTextures146[] = {1, 4, 3, 2, 147, 38, 140};
static const u32 sTextures147[] = {47, 150, 91};
static const u32 sTextures148[] = {186, 179, 114, 194, 2, 193};
static const u32 sTextures149[] = {251};
static const u32 sTextures150[] = {2, 128, 177, 171, 178, 174, 175, 37};
static const u32 sTextures151[] = {188, 209, 46, 8};
static const u32 sTextures152[] = {2, 128, 177, 171, 178, 174, 175, 37};
static const u32 sTextures153[] = {187, 46, 48, 2, 108, 86, 70};
static const u32 sTextures154[] = {2, 128, 125, 127, 126, 91};
static const u32 sTextures155[] = {77, 78};
static const u32 sTextures156[] = {2, 50, 51, 224};
static const u32 sTextures157[] = {55, 114, 86, 2, 195, 194, 172, 173, 176, 190};
static const u32 sTextures158[] = {55, 2, 194, 195, 172, 176, 173, 98, 86, 171, 178, 174, 175};
static const u32 sTextures159[] = {186, 252};
static const u32 sTextures160[] = {186, 252};
static const u32 sTextures161[] = {245, 89, 149, 70, 243};
static const u32 sTextures162[] = {150};
static const u32 sTextures163[] = {112};
static const u32 sTextures164[] = {72, 73, 33};
static const u32 sTextures165[] = {90};
static const u32 sTextures166[] = {72, 73, 33};
static const u32 sTextures167[] = {149};
static const u32 sTextures168[] = {196};
static const u32 sTextures169[] = {91, 9, 141, 142};
static const u32 sTextures170[] = {216};
static const u32 sTextures171[] = {204, 217, 213};
static const u32 sTextures172[] = {151};
static const u32 sTextures173[] = {230, 76};
static const u32 sTextures174[] = {151};
static const u32 sTextures175[] = {35, 189, 91, 9, 76};
static const u32 sTextures176[] = {137, 164, 44, 55};
static const u32 sTextures177[] = {187, 248, 249};
static const u32 sTextures178[] = {52, 55, 69, 9};
static const u32 sTextures179[] = {55, 220, 88, 87};
static const u32 sTextures180[] = {148, 72, 74};
static const u32 sTextures181[] = {92};
static const u32 sTextures182[] = {134, 228, 86};
static const u32 sTextures183[] = {92, 99, 96, 95, 201};
static const u32 sTextures184[] = {257, 80};
static const u32 sTextures185[] = {218, 67, 205, 213, 219};
static const u32 sTextures186[] = {187};
static const u32 sTextures187[] = {146};
static const u32 sTextures188[] = {146};
static const u32 sTextures189[] = {153, 146, 226};
static const u32 sTextures190[] = {153, 146, 225};
static const u32 sTextures191[] = {153, 146, 227};
static const u32 sTextures192[] = {153, 146, 8};
static const u32 sTextures193[] = {153, 146, 9};
static const u32 sTextures194[] = {153, 146, 11};
static const u32 sTextures195[] = {153, 132, 146};
static const u32 sTextures196[] = {153, 130, 146};
static const u32 sTextures197[] = {153, 133, 146};
static const u32 sTextures198[] = {246};
static const u32 sTextures199[] = {84, 39};
static const u32 sTextures200[] = {25, 146};
static const u32 sTextures201[] = {25, 146};
static const u32 sTextures202[] = {25, 146, 115};
static const u32 sTextures203[] = {149, 155};
static const u32 sTextures204[] = {150};
static const u32 sTextures205[] = {156};
static const u32 sTextures206[] = {157, 147};
static const u32 sTextures207[] = {150, 158, 156, 148, 188};
static const u32 sTextures208[] = {155};
static const u32 sTextures209[] = {81, 155, 13, 223};
static const u32 sTextures210[] = {223, 155, 13, 184, 58};
static const u32 sTextures211[] = {157};
static const u32 sTextures212[] = {8, 158, 157};
static const u32 sTextures213[] = {11, 148, 147};
static const u32 sTextures214[] = {259};
static const u32 sTextures215[] = {9, 150, 70};
static const u32 sTextures216[] = {167, 163};
static const u32 sTextures217[] = {256, 156};
static const u32 sTextures218[] = {13, 156, 155};
static const u32 sTextures219[] = {55, 143, 148, 150, 156, 158, 52, 114, 26, 86, 237, 197};
static const u32 sTextures220[] = {70, 238, 190};
static const u32 sTextures221[] = {187, 238, 243};
static const u32 sTextures222[] = {25, 187, 165, 154};
static const u32 sTextures223[] = {139, 242, 161};
static const u32 sTextures224[] = {154};
static const u32 sTextures225[] = {154};
static const u32 sTextures226[] = {94, 37, 203, 209};
static const u32 sTextures227[] = {55, 15, 98, 97};
static const u32 sTextures228[] = {85, 52};
static const u32 sTextures229[] = {23, 33, 91};
static const u32 sTextures230[] = {15, 154};
static const u32 sTextures231[] = {154};
static const u32 sTextures232[] = {179, 115, 243, 28, 22, 198};
static const u32 sTextures233[] = {179, 37, 49, 199, 207, 190, 26, 86};
static const u32 sTextures234[] = {165, 244, 8};
static const u32 sTextures235[] = {165, 242, 11};
static const u32 sTextures236[] = {165, 242, 12};
static const u32 sTextures237[] = {165, 242, 9};
static const u32 sTextures238[] = {165, 242, 13};
static const u32 sTextures239[] = {165, 242, 14};
static const u32 sTextures240[] = {187, 91};
static const u32 sTextures241[] = {187, 91};
static const u32 sTextures242[] = {187, 91};
static const u32 sTextures243[] = {187, 91};
static const u32 sTextures244[] = {190, 253, 189, 118};
static const u32 sTextures245[] = {25, 165, 187, 67};
static const u32 sTextures246[] = {255, 163};
static const u32 sTextures247[] = {255, 163};
static const u32 sTextures248[] = {213, 205};
static const u32 sTextures249[] = {56};
static const u32 sTextures250[] = {211, 33};
static const u32 sTextures251[] = {211};
static const u32 sTextures252[] = {205, 63, 67, 204, 87};
static const u32 sTextures253[] = {233};
static const u32 sTextures254[] = {67, 147};
static const u32 sTextures255[] = {33, 256, 254, 199, 37, 146};
static const u32 sTextures256[] = {57, 63};
static const u32 sTextures257[] = {33, 181, 109, 197};
static const u32 sTextures258[] = {233};
static const u32 sTextures259[] = {98, 94};
static const u32 sTextures260[] = {68, 233, 110, 112, 111};
static const u32 sTextures261[] = {135, 55, 202, 79, 72, 33};
static const u32 sTextures262[] = {205, 35, 98, 67};
static const u32 sTextures263[] = {5};
static const u32 sTextures264[] = {72, 116};
static const u32 sTextures265[] = {33, 147};
static const u32 sTextures266[] = {179};
static const u32 sTextures267[] = {33, 199, 233};
static const u32 sTextures268[] = {233};
static const u32 sTextures269[] = {186, 129};
static const u32 sTextures270[] = {33, 72, 74};
static const u32 sTextures271[] = {91, 98, 96, 94};

static const u32 *const sPtkTextures[] = {
    sTextures000, sTextures001, sTextures002, sTextures003, sTextures004, sTextures005, sTextures006, sTextures007,
    sTextures008, sTextures009, sTextures010, sTextures011, sTextures012, sTextures013, sTextures014, sTextures015,
    sTextures016, sTextures017, sTextures018, sTextures019, sTextures020, sTextures021, sTextures022, sTextures023,
    sTextures024, sTextures025, sTextures026, sTextures027, sTextures028, sTextures029, sTextures030, sTextures031,
    sTextures032, sTextures033, sTextures034, sTextures035, sTextures036, sTextures037, sTextures038, sTextures039,
    sTextures040, sTextures041, sTextures042, sTextures043, sTextures044, sTextures045, sTextures046, sTextures047,
    sTextures048, sTextures049, sTextures050, sTextures051, sTextures052, sTextures053, sTextures054, sTextures055,
    sTextures056, sTextures057, sTextures058, sTextures059, sTextures060, sTextures061, sTextures062, sTextures063,
    sTextures064, sTextures065, sTextures066, sTextures067, sTextures068, sTextures069, sTextures070, sTextures071,
    sTextures072, sTextures073, sTextures074, sTextures075, sTextures076, sTextures077, sTextures078, sTextures079,
    sTextures080, sTextures081, sTextures082, sTextures083, sTextures084, sTextures085, sTextures086, sTextures087,
    sTextures088, sTextures089, sTextures090, sTextures091, sTextures092, sTextures093, sTextures094, sTextures095,
    sTextures096, sTextures097, sTextures098, sTextures099, sTextures100, sTextures101, sTextures102, sTextures103,
    sTextures104, sTextures105, sTextures106, sTextures107, sTextures108, sTextures109, sTextures110, sTextures111,
    sTextures112, sTextures113, sTextures114, sTextures115, sTextures116, sTextures117, sTextures118, sTextures119,
    sTextures120, sTextures121, sTextures122, sTextures123, sTextures124, sTextures125, sTextures126, sTextures127,
    sTextures128, sTextures129, sTextures130, sTextures131, sTextures132, sTextures133, sTextures134, sTextures135,
    sTextures136, sTextures137, sTextures138, sTextures139, sTextures140, sTextures141, sTextures142, sTextures143,
    sTextures144, sTextures145, sTextures146, sTextures147, sTextures148, sTextures149, sTextures150, sTextures151,
    sTextures152, sTextures153, sTextures154, sTextures155, sTextures156, sTextures157, sTextures158, sTextures159,
    sTextures160, sTextures161, sTextures162, sTextures163, sTextures164, sTextures165, sTextures166, sTextures167,
    sTextures168, sTextures169, sTextures170, sTextures171, sTextures172, sTextures173, sTextures174, sTextures175,
    sTextures176, sTextures177, sTextures178, sTextures179, sTextures180, sTextures181, sTextures182, sTextures183,
    sTextures184, sTextures185, sTextures186, sTextures187, sTextures188, sTextures189, sTextures190, sTextures191,
    sTextures192, sTextures193, sTextures194, sTextures195, sTextures196, sTextures197, sTextures198, sTextures199,
    sTextures200, sTextures201, sTextures202, sTextures203, sTextures204, sTextures205, sTextures206, sTextures207,
    sTextures208, sTextures209, sTextures210, sTextures211, sTextures212, sTextures213, sTextures214, sTextures215,
    sTextures216, sTextures217, sTextures218, sTextures219, sTextures220, sTextures221, sTextures222, sTextures223,
    sTextures224, sTextures225, sTextures226, sTextures227, sTextures228, sTextures229, sTextures230, sTextures231,
    sTextures232, sTextures233, sTextures234, sTextures235, sTextures236, sTextures237, sTextures238, sTextures239,
    sTextures240, sTextures241, sTextures242, sTextures243, sTextures244, sTextures245, sTextures246, sTextures247,
    sTextures248, sTextures249, sTextures250, sTextures251, sTextures252, sTextures253, sTextures254, sTextures255,
    sTextures256, sTextures257, sTextures258, sTextures259, sTextures260, sTextures261, sTextures262, sTextures263,
    sTextures264, sTextures265, sTextures266, sTextures267, sTextures268, sTextures269, sTextures270, sTextures271,
};

cPtkTgaResource::cPtkTgaResource() {
    mNext    = NULL;
    mTexKey  = 0;
    mPlttKey = 0;
}

cPtkTgaResource::~cPtkTgaResource() {
    this->Unload();
}

inline void cPtkTgaResource::AllocateVram() {
    mTexKey = NNS_GfdAllocTexVram(mTexture.GetTextureSize(), mTexture.mFormat == GX_TEXFMT_COMP4x4, 0);
    if (mTexture.HasPalette()) {
        mPlttKey = NNS_GfdAllocPlttVram(mTexture.GetPaletteSize(), mTexture.mFormat == GX_TEXFMT_PLTT4, 0);
    }
}

bool cPtkTgaResource::Load(const char *name, const void *params) {
    if (!mTexture.Load(name)) {
        return false;
    }
    this->AllocateVram();
    return true;
}

bool cPtkTgaResource::Load(const FSFileID *id, const void *params) {
    if (!mTexture.Load(id)) {
        return false;
    }
    this->AllocateVram();
    return true;
}

void cPtkTgaResource::Unload() {
    if (mTexKey) {
        NNS_GfdFreeTexVram(mTexKey);
        mTexKey = 0;
    }
    if (mPlttKey) {
        NNS_GfdFreePlttVram(mPlttKey);
        mPlttKey = 0;
    }
    mTexture.Clear();
}

void cPtkTgaResource::Upload() {
    u8 *texture = mTexture.GetTexture();
    if (texture) {
        GX_LoadTex(texture, NNS_GfdGetTexKeyAddr(mTexKey), mTexture.GetTextureSize());
        if (mTexture.HasPalette()) {
            u8 *palette = mTexture.GetPalette();
            GX_LoadTexPltt(palette, NNS_GfdGetPlttKeyAddr(mPlttKey), mTexture.GetPaletteSize());
        }
    }
}

cPtkTgaResourceManager::cPtkTgaResourceManager() {
    mResources = NULL;
    mPending   = NULL;
}

cPtkTgaResourceManager::~cPtkTgaResourceManager() {
    if (mResources) {
        delete[] mResources;
    }
}

void cPtkTgaResourceManager::QueueUpload(cPtkTgaResource *resource) {
    resource->mNext = mPending;
    mPending        = resource;
}

void cPtkTgaResourceManager::Init() {
    mFiles.Load("ptk_tga_file_name.bin", "%s.nnstga");
    mResources = new(0, NULL, 0) cPtkTgaResource[mFiles.mCount];
}

void cPtkTgaResourceManager::Destroy() {
    if (mResources) {
        delete[] mResources;
        mResources = NULL;
    }
    mFiles.Free();
}

cResource *cPtkTgaResourceManager::GetResource(u32 index) {
    return &mResources[index];
}

const cResource *cPtkTgaResourceManager::GetResource(u32 index) const {
    return &mResources[index];
}

bool cPtkTgaResourceManager::Load(cResource *resource, u32 index) {
    cPtkTgaResource *texture = dynamic_cast<cPtkTgaResource *>(resource);
    const FSFileID *id       = mFiles.Get(index);
    if (id == NULL) {
        return false;
    }
    bool loaded = texture->Load(id, NULL);
    if (loaded && !texture->GetRefCount()) {
        this->QueueUpload(texture);
    }
    return loaded;
}

void cPtkTgaResourceManager::Unload(cResource *resource, u32 index) {
    cPtkTgaResource *texture = dynamic_cast<cPtkTgaResource *>(resource);
    cPtkTgaResource **link   = &mPending;
    while (*link) {
        if (texture == *link) {
            *link          = texture->mNext;
            texture->mNext = NULL;
            break;
        }
        link = &(*link)->mNext;
    }
    cResourceManager::Unload(resource, index);
}

u32 cPtkTgaResourceManager::GetCount() const {
    return mFiles.mCount;
}

void cPtkTgaResourceManager::UploadTextures(bool beginEnd) {
    cPtkTgaResource *texture = mPending;
    if (!texture) {
        return;
    }
    if (beginEnd) {
        GX_BeginLoadTex();
        GX_BeginLoadTexPltt();
    }
    do {
        texture->Upload();
        texture = texture->mNext;
    } while (texture);
    if (beginEnd) {
        GX_EndLoadTex();
        GX_EndLoadTexPltt();
    }
}

void cPtkTgaResourceManager::ClearPending(bool freeTextures) {
    cPtkTgaResource **link = &mPending;
    for (;;) {
        cPtkTgaResource *texture = *link;
        if (!texture) {
            return;
        }
        if (freeTextures) {
            texture->mTexture.Free();
        }
        *link = NULL;
        link  = &texture->mNext;
    }
}

const cPtkTgaResource *cPtkTgaResourceManager::GetTexture(u32 index) const {
    const cResource *resource = this->GetLoaded(index);
    if (resource) {
        return dynamic_cast<const cPtkTgaResource *>(resource);
    }
    return NULL;
}

cPtkResource::cPtkResource() {}

cPtkResource::~cPtkResource() {}

bool cPtkResource::Load(const char *name, const void *params) {
    return mBuffer.Load(name);
}

bool cPtkResource::Load(const FSFileID *id, const void *params) {
    if (id == NULL) {
        return false;
    }
    return mBuffer.Load(*id);
}

void cPtkResource::Unload() {
    mBuffer.Free();
}

const cPtkResource::Emitter *cPtkResource::GetEmitter(u32 index) const {
    const Header *header = this->GetHeader();
    if (header && index < header->mEmitterCount) {
        return &((const Emitter *) (header + 1))[index];
    }
    return NULL;
}

cPtkResourceManager::cPtkResourceManager() {
    mResources = NULL;
}

cPtkResourceManager::~cPtkResourceManager() {
    if (mResources) {
        delete[] mResources;
    }
}

void cPtkResourceManager::Init() {
    cFile::ChangeDir("/partikun");
    mTextures.Init();
    mNames.Load("ptk_file_name.bin");
    mFiles.Load("ptk_file_name.bin", "%s.ptk");
    mResources = new(0, NULL, 0) cPtkResource[mFiles.mCount];
}

void cPtkResourceManager::Destroy() {
    if (mResources) {
        delete[] mResources;
        mResources = NULL;
    }
    mNames.Free();
    mFiles.Free();
    mTextures.Destroy();
}

cResource *cPtkResourceManager::GetResource(u32 index) {
    return &mResources[index];
}

const cResource *cPtkResourceManager::GetResource(u32 index) const {
    return &mResources[index];
}

bool cPtkResourceManager::Load(cResource *resource, u32 index) {
    cPtkResource *particle = dynamic_cast<cPtkResource *>(resource);
    cFile::ChangeDir("/partikun");
    const FSFileID *id = mFiles.Get(index);
    if (id == NULL) {
        return false;
    }
    bool loaded = particle->Load(id, NULL);
    if (loaded) {
        const cPtkResource::Header *header = particle->GetHeader();
        const u32 *textures                = sPtkTextures[index];
        for (u32 i = 0; i < header->mTextureCount; ++i) {
            mTextures.Acquire(*textures++);
        }
    }
    return loaded;
}

void cPtkResourceManager::Unload(cResource *resource, u32 index) {
    cPtkResource *particle             = dynamic_cast<cPtkResource *>(resource);
    const cPtkResource::Header *header = particle->GetHeader();
    const u32 *textures                = sPtkTextures[index];
    for (u32 i = 0; i < header->mTextureCount; ++i) {
        mTextures.Release(*textures++);
    }
    particle->Unload();
}

u32 cPtkResourceManager::GetCount() const {
    return mFiles.mCount;
}

const cPtkResource *cPtkResourceManager::GetParticle(u32 index) const {
    const cResource *resource = this->GetLoaded(index);
    if (resource) {
        return dynamic_cast<const cPtkResource *>(resource);
    }
    return NULL;
}

const cPtkTgaResource *cPtkResourceManager::GetTexture(u32 index, u32 emitter) const {
    const cPtkResource *particle = this->GetParticle(index);
    if (particle) {
        const cPtkResource::Emitter *entry = particle->GetEmitter(emitter);
        if (entry && entry->mTextureIndex >= 0) {
            return mTextures.GetTexture(sPtkTextures[index][entry->mTextureIndex]);
        }
    }
    return NULL;
}
