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

  local1.camera = GetCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  ChangeCameraDist(130, 1)
  LoadMesData("d0908.msg")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  EventCameraMode()
  local1.BOSS = LoadUnit(19, 103)
  SetUnitDir(local1.BOSS, 1)
  SetUnitPos(local1.BOSS, 7, 0.0078, 1.93)
  local1.rusifi = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitDir(0, 3)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.LICIRU, 3)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z + 0.2)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitPos(local1.rusifi, local1.x + 0.2, local1.y, local1.z - 0.4)
  SetUnitPos(local1.LICIRU, local1.x + 0.4, local1.y, local1.z + 0.2)
  SetUnitDir(local1.BOSS, 1)
  SetUnitMotion(local1.BOSS, 8)
  WaitUnitMotion(local1.BOSS)
  SetUnitFixMotionFlag(local1.BOSS, false)
  SetCameraPos(8, 0.0078, 2.05)
  MoveCameraToUnit(local1.BOSS, 1)
  WaitMoveCamera()
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.rusifi, 2)
  SetUnitFixMotionFlag(local1.rusifi, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  Fadein(true, false, 60)
  WaitFade()
  SetUnitAlpha(local1.BOSS, 0, 1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  PlaySe(58)
  CreateEffect(local1.x - 0.1, local1.y + 0.1, local1.z + 0.2, 2, 114)
  WaitTime(1)
  UnloadUnit(local1.BOSS)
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
  SetMes(0)
  WaitTime(0.5)
  WaitFrame(30)
  local1.ax, local1.ay, local1.az = GetUnitPos(0)
  local1.rx, local1.ry, local1.rz = GetUnitPos(local1.rusifi)
  local1.lx, local1.ly, local1.lz = GetUnitPos(local1.LICIRU)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ShakeCamera(0, 0)
  ChangeMap(31, 6, 0)
  PlaySe(555)
  ShakeCamera(-1, 0.1)
  SetCameraPos(-6, 0.0078, 3.95)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  Fadeout(true, false, 1, 1)
  WaitFade()
  DispMapModel(0, false)
  PlaySe(51)
  ShakeCamera(0, 0)
  Fadein(true, false, 120)
  WaitFade()
  WaitTime(1)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeMap(31, 5, 0)
  SetUnitPos(0, local1.ax, local1.ay, local1.az)
  CharCameraMode(0)
  local1.rusifi = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(local1.rusifi, local1.rx, local1.ry, local1.rz)
  SetUnitPos(local1.LICIRU, local1.lx, local1.ly, local1.lz)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  SetUnitDir(local1.rusifi, 0)
  SetUnitDir(local1.LICIRU, 3)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.LICIRU)
  UnloadMesData()
  ChangeCameraDist(local1.camera, 1)
  OnGameFlag(318)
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
