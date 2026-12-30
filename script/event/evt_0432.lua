do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1001-1063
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

  local function GetMidpoint(unit1, unit2) -- lines 1067-1079
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function TurnToUnit(unit, target) -- lines 1081-1111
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
  LoadMesData("d0432.msg")
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(20, 66)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetEventMoveSpeedRate(0, 0.6)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  if local1.z > 0 then
    SetUnitPos(0, -5.5, 0.0078, 1.61)
    SetUnitPos(local1.HEROINE, -5.2, 0.0078, 1.81)
    SetUnitPos(local1.RUCIFY, -5.35, 0.0078, 2.01)
  else
    SetUnitPos(0, -5.5, 0.0078, -2.34)
    SetUnitPos(local1.HEROINE, -5.2, 0.0078, -2.14)
    SetUnitPos(local1.RUCIFY, -5.35, 0.0078, -1.94)
  end
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  MoveUnit(0, -0.5, 0, 0, true)
  MoveUnit(local1.HEROINE, -0.4, 0, -0.01, true)
  MoveUnit(local1.RUCIFY, -0.4, 0, -0.01, true)
  WaitMoveUnit(0)
  WaitTime(0.25)
  SetUnitDir(local1.RUCIFY, 0)
  WaitTime(0.25)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetUnitDir(0, 7)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(1.5)
  TurnToUnit(0, local1.RUCIFY)
  SetMes(0)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  MoveCamera(30, -10, 0, -4)
  WaitTime(0.2)
  SetMes(1)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 3)
  WaitMoveCamera()
  WaitTime(0.5)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.25)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitMoveCamera()
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  CharCameraMode(0)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(camera) -- Original bug: camera is nil. It should be local1.camera
  OnGameFlag(76)
  OffGameFlag(4000)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
end
