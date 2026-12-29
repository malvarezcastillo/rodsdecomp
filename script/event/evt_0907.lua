Fadeout(false, true, 0, 60)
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

  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  ChangeCameraDist(130, 1)
  LoadMesData("d0907.msg")
  local1.BOSS = LoadUnit(19, 103)
  local1.rusifi = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  EventCameraMode()
  SetUnitScriptFile(local1.BOSS, "/script/event/evt_0908.lbn")
  SetUnitDir(0, 3)
  SetUnitDir(local1.BOSS, 3)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitPos(0, 8, 0.0078, 2.3)
  SetUnitPos(local1.BOSS, 6, 0.0078, 1.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitPos(local1.rusifi, local1.x + 0.2, local1.y, local1.z - 0.4)
  SetUnitPos(local1.LICIRU, local1.x + 0.4, local1.y, local1.z + 0.2)
  SetCameraPos(7, 0.0078, 1.68)
  MoveCameraBetween(0, local1.rusifi, 1)
  WaitMoveCamera()
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(0, 0, 96, true)
  StartEmotion(local1.rusifi, 0)
  StartEmotion(local1.LICIRU, 0)
  WaitTime(0.7)
  EndEmotion(0)
  EndEmotion(local1.rusifi)
  EndEmotion(local1.LICIRU)
  MoveCameraToUnit(local1.BOSS, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  CharCameraMode(local1.BOSS)
  SetUnitDir(local1.BOSS, 1)
  StartEmotion(local1.BOSS, 0, 80, true)
  WaitTime(0.7)
  EndEmotion(local1.BOSS)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.BOSS, 0.5)
  MoveUnit(local1.BOSS, 0.5, 0, 0.2, true)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetCameraToUnit(local1.BOSS)
  MoveCameraBetween(0, local1.rusifi, 10)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.rusifi, 2)
  SetUnitFixMotionFlag(local1.rusifi, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.LICIRU)
  UnloadMesData()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  PlacePartyNearHero()
  OnGameFlag(322)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
