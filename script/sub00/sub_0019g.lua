Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1003-1065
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

  local function MoveCameraToUnit(unit, duration) -- lines 1070-1074
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  LoadMesData("s0019g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1082-1089
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DispExtraCharacter(false)
  SetUnitPos(0, 16.255, 0.0078, -6.302)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(0, 1)
  OnGameFlag(4000)
  OnGameFlag(4001)
  OnGameFlag(4004)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  MoveCameraToUnit(0, 1)
  CharCameraMode(0)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  MoveUnit(0, 17.3798, 0.0078, -5.591)
  WaitMoveUnit(0)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(1.7)
  MoveUnit(0, 17.1045, 0.0078, -3.2593)
  WaitMoveUnit(0)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  effID = CreateEffect(16.6741, 0.0078, -3.174, 2, 236)
  PlaySe(115, 60)
  WaitTime(0.3)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(0, 16.8366, 0.0078, -3.0408)
  WaitMoveUnit(0)
  WaitTime(0.7)
  PlaySe(4, 127)
  SetMes(1)
  WaitTime(0.5)
  AddItem(22, 11, 1)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OffGameFlag(4000)
  OffGameFlag(4001)
  OffGameFlag(4004)
  UnloadMesData()
  OnGameFlag(539)
  Fadein(true, true, 60)
  WaitFade()
end
