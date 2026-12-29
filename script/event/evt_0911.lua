Fadeout(true, true, 0, 60)
WaitFade()
if SearchUnitID(20, 58) ~= -1 then
  SetUnitDisp(SearchUnitID(20, 58), false)
end
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1000-1002
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1004-1010
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1012-1015
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1018-1049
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
  local1.BOSS = LoadUnit(19, 104)
  ChangeCameraDist(130, 1)
  LoadMesData("d0911.msg")
  EventCameraMode()
  SetUnitScriptFile(local1.BOSS, "/script/event/evt_0912.lbn")
  SetUnitDir(0, 3)
  SetUnitDir(local1.BOSS, 1)
  SetUnitPos(0, -5.6, 0.0078, -5)
  SetUnitPos(local1.BOSS, -7, 0.0078, -6)
  MoveCameraToUnit(local1.BOSS, 1)
  WaitMoveCamera()
  local1.rusifi = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitPos(local1.rusifi, local1.x + 0.2, local1.y, local1.z - 0.4)
  SetUnitPos(local1.LICIRU, local1.x + 0.4, local1.y, local1.z + 0.2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  SetUnitDir(local1.rusifi, 3)
  SetUnitDir(local1.LICIRU, 3)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.rusifi, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 36, 1)
  PlaySe(55)
  SetMes(1)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.rusifi, 2)
  SetUnitFixMotionFlag(local1.rusifi, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.LICIRU)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  UnloadMesData()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  SetUnitPos(0, local1.x - 0.5, local1.y, local1.z - 0.3)
  PlacePartyNearHero()
  OnGameFlag(324)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
