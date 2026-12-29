do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1059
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

  local1.x, local1.y, local1.z = 0

  local function GetMidpoint(unit1, unit2) -- lines 1063-1075
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function TurnToUnit(unit, target) -- lines 1077-1107
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  Fadeout(true, true, 0, 60)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  local1.camera = GetCameraDist()
  ChangeCameraDist(136, 1)
  OnGameFlag(4000)
  OnGameFlag(4015)
  LoadMesData("d0436.msg")
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(20, 66)
  local1.OUGONTYUU = LoadUnit(19, 71)
  SetUnitPos(local1.OUGONTYUU, 2.2, 0.0078, -7.76)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  if local1.z < -9 then
    SetUnitPos(0, -4.5, 0.0078, -12.3)
    SetUnitPos(local1.HEROINE, -4.8, 0.0078, -12.1)
    SetUnitPos(local1.RUCIFY, -4.65, 0.0078, -11.9)
  else
    SetUnitPos(0, -4.5, 0.0078, -8.34)
    SetUnitPos(local1.HEROINE, -4.8, 0.0078, -8.14)
    SetUnitPos(local1.RUCIFY, -4.65, 0.0078, -7.94)
  end
  SetUnitDir(0, 6)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.RUCIFY, 1)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  MoveUnit(0, 0.5, 0, 0, true)
  MoveUnit(local1.HEROINE, 0.4, 0, -0.01, true)
  MoveUnit(local1.RUCIFY, 0.4, 0, -0.01, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 1)
  WaitTime(1)
  SetUnitDir(local1.RUCIFY, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  TurnToUnit(0, local1.OUGONTYUU)
  TurnToUnit(local1.HEROINE, local1.OUGONTYUU)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  local1.x, local1.y, local1.z = GetUnitPos(local1.OUGONTYUU)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  MoveUnit(local1.OUGONTYUU, -0.5, 0, 3, true)
  MoveCamera(120, -0.5, 0, 2, true)
  WaitMoveUnit(local1.OUGONTYUU)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.HEROINE)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitDir(0, 2)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.OUGONTYUU)
  HideParty(1, false)
  HideParty(2, false)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  OnGameFlag(78)
  OffGameFlag(4000)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
end
