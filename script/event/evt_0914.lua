Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 996-998
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1000-1006
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1008-1011
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1014-1045
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  OnGameFlag(4000)
  local1.camera = GetCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  ChangeCameraDist(130, 1)
  LoadMesData("d0914.msg")
  EventCameraMode()
  SetUnitDir(0, 3)
  local1.BOSS = LoadUnit(19, 104)
  SetUnitDir(local1.BOSS, 1)
  SetUnitPos(local1.BOSS, 0.8, 0.0078, -7)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z + 0.2)
  MoveCameraToUnit(local1.BOSS, 1)
  WaitMoveCamera()
  local1.rusifi = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitPos(local1.rusifi, local1.x + 0.2, local1.y, local1.z + 0.4)
  SetUnitPos(local1.LICIRU, local1.x + 0.4, local1.y, local1.z - 0.2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.LICIRU, 0)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.rusifi, 2)
  SetUnitFixMotionFlag(local1.rusifi, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  Fadein(true, false, 60)
  WaitFade()
  SetUnitMotion(local1.BOSS, 8)
  SetUnitFixMotionFlag(local1.BOSS, false)
  WaitTime(0.5)
  SetUnitAlpha(local1.BOSS, 0, 1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  PlaySe(58)
  CreateEffect(local1.x, local1.y + 0.1, local1.z, 2, 114)
  WaitTime(1)
  WaitTime(0.5)
  WaitTime(0.5)
  PlaySe(555, 64)
  ShakeCamera(-1, 0.1)
  WaitTime(0.3)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.rusifi, 1)
  SetUnitFixMotionFlag(local1.rusifi, false)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.rusifi, 0, 1)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  MoveCameraToUnit(0, 45)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitFrame(30)
  local1.ax, local1.ay, local1.az = GetUnitPos(0)
  local1.rx, local1.ry, local1.rz = GetUnitPos(local1.rusifi)
  local1.lx, local1.ly, local1.lz = GetUnitPos(local1.LICIRU)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ShakeCamera(0, 0)
  ChangeMap(30, 0, 0)
  PlaySe(555)
  ShakeCamera(-1, 0.1)
  SetCameraPos(-7.4, 0.0078, -10.2)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  OnGameFlag(321)
  SetMainQuestID(81)
  Fadeout(true, false, 1, 1)
  WaitFade()
  ShakeCamera(0, 0)
  PlaySe(184)
  local1.eff0 = CreateEffect(-7.5, -0.0522, -10, 2, 148)
  Fadein(true, false, 120)
  WaitFade()
  WaitTime(2)
  Fadeout(true, false, 0, 60)
  WaitFade()
  DeleteEffect(local1.eff0)
  ChangeMap(31, 1, 0)
  local1.rusifi = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, local1.ax, local1.ay, local1.az)
  SetUnitPos(local1.rusifi, local1.rx, local1.ry, local1.rz)
  SetUnitPos(local1.LICIRU, local1.lx, local1.ly, local1.lz)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  SetUnitDir(0, 2)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.LICIRU, 0)
  SetCameraPos(local1.ax + 0.2, local1.ay, local1.az + 0.1 + -0.25)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.LICIRU)
  UnloadMesData()
  ChangeCameraDist(local1.camera, 1)
  CharCameraMode(0)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  PlacePartyNearHero()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
