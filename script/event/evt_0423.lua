do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1053
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  local function GetMidpoint(unit1, unit2) -- lines 1057-1069
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1073-1095
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function TurnToUnit(unit, target) -- lines 1099-1129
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
  OnGameFlag(4000)
  OnGameFlag(75)
  ChangeMap(21, 4, 0)
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0423.msg")
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  local1.HEROINE = LoadUnit(20, 66)
  local1.RUCIFY = LoadUnit(2, 1)
  SetUnitAlpha(0, 0, 0)
  SetUnitAlpha(local1.RUCIFY, 0, 0)
  SetUnitAlpha(local1.HEROINE, 0, 0)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 0)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitPos(0, 0.05, 0.0078, 0.65)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  EventCameraMode()
  SetCameraPos(-0.38, 0.0078, 1)
  Fadein(true, false, 120)
  MoveCamera(120, 0.68, 0.0078, 1.25)
  SetUnitAlpha(0, 1, 1)
  MoveUnit(0, 0.68, 0.0078, 1.5)
  WaitTime(0.75)
  SetUnitAlpha(local1.RUCIFY, 1, 1)
  SetUnitPos(local1.RUCIFY, 0.05, 0.0078, 0.65)
  MoveUnit(local1.RUCIFY, 0.4, 0.0078, 1.2)
  WaitTime(0.75)
  SetUnitAlpha(local1.HEROINE, 1, 1)
  SetUnitPos(local1.HEROINE, 0.05, 0.0078, 0.65)
  MoveUnit(local1.HEROINE, 0.2, 0.0078, 1.35)
  WaitFade()
  WaitTime(1)
  SetMes(14)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.RUCIFY, 0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 1)
  MoveUnit(0, 0.9, 0, 0.1, true)
  WaitTime(0.25)
  StartAutoEmotion(local1.RUCIFY, 15, 1)
  MoveUnit(local1.RUCIFY, 0.15, 0, 0.15, true)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(0.25)
  SetMes(4)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(local1.RUCIFY, local1.HEROINE)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(local1.HEROINE, 15, 1.5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, 0.1, 0, 0.1, true)
  MoveCamera(30, 0.05, 0, 0.05, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 10, 1.5)
  PlaySe(55)
  WaitTime(2)
  SetMes(8)
  WaitTime(1)
  ShakeCamera(15, 0.5)
  SetMes(9)
  WaitTime(0.5)
  PlaySe(41)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  WaitTime(0.2)
  SetUnitDir(0, 7)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 3)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  MoveUnit(local1.RUCIFY, -0.15, 0, -0.15, true)
  WaitMoveUnit(local1.RUCIFY)
  WaitTime(0.5)
  SetMes(11)
  MoveUnit(0, -0.9, 0, -0.1, true)
  WaitMoveUnit(0)
  SetUnitDir(0, 3)
  SetMes(12)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, 0)
  TurnToUnit(local1.HEROINE, 0)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(13)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  CharCameraMode(0)
  ChangeCameraDist(camera) -- Original bug: camera is nil. It should be local1.camera
  PlacePartyNearHero()
  OffGameFlag(4000)
  OffGameFlag(4001)
  Fadein(true, true, 60)
  WaitFade()
end
