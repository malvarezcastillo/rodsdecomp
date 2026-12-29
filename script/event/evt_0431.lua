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
    local1.jLC.x, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jLC.x, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function TurnToUnit(unit, target) -- lines 1097-1127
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

  OnGameFlag(4001)
  ChangeMap(28, 0, 0)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  DeleteAllEnemy()
  LoadMesData("d0431.msg")
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 19)
  SetEventMoveSpeedRate(0, 0.8)
  SetEventMoveSpeedRate(local1.HEROINE, 0.8)
  SetEventMoveSpeedRate(local1.LICIRU, 0.8)
  SetUnitPos(0, -15.05, 0.0078, -16.8)
  SetUnitAlpha(0, 0, 0)
  SetUnitAlpha(local1.LICIRU, 0, 0)
  SetUnitAlpha(local1.HEROINE, 0, 0)
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.LICIRU, 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  CharCameraMode(0)
  Fadein(true, false, 60)
  SetUnitAlpha(0, 1, 1)
  MoveUnit(0, 0.05, 0, 1.5, true)
  WaitTime(0.75)
  SetUnitAlpha(local1.HEROINE, 1, 1)
  SetUnitPos(local1.HEROINE, -15.05, 0.0078, -16.8)
  MoveUnit(local1.HEROINE, 0.3, 0.0078, 1.3, true)
  WaitTime(0.75)
  SetUnitAlpha(local1.LICIRU, 1, 1)
  SetUnitPos(local1.LICIRU, -15.05, 0.0078, -16.8)
  MoveUnit(local1.LICIRU, -0.2, 0.0078, 1.1, true)
  WaitMoveUnit(local1.LICIRU)
  TurnToUnit(local1.LICIRU, 0)
  WaitTime(0.75)
  SetMes(0)
  WaitTime(0.5)
  TurnToUnit(0, local1.HEROINE)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.HEROINE)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(1)
  WaitTime(0.5)
  TurnToUnit(local1.HEROINE, 0)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.4)
  SetEventMoveSpeedRate(local1.LICIRU, 0.5)
  MoveCamera(90, 0.5, 0, 0.3, true)
  MoveUnit(0, 0.8, 0, 0.4, true)
  WaitTime(0.5)
  MoveUnit(local1.HEROINE, 0.3, 0, 0.3, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  TurnToUnit(0, local1.LICIRU)
  WaitTime(1)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.75)
  TurnToUnit(local1.HEROINE, local1.LICIRU)
  WaitTime(0.75)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 15, 2)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(5)
  MoveCamera(60, 0.7, 0, 0.7, true)
  MoveUnit(local1.LICIRU, 0.5, 0, 0.8, true)
  WaitTime(1)
  TurnToUnit(local1.HEROINE, local1.LICIRU)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(0, 0)
  WaitTime(1.5)
  SetMes(6)
  WaitTime(0.5)
  MoveCamera(30, -0.15, 0, 0, true)
  WaitMoveCamera()
  StartAutoEmotion(local1.LICIRU, 10, 1.5)
  WaitTime(2)
  SetMes(7)
  WaitTime(0.5)
  MoveCamera(30, 0.3, 0, 0, true)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(1.5)
  SetMes(8)
  WaitTime(0.5)
  MoveCamera(30, -0.15, 0, 0, true)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(9)
  StopBgm(60)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  MoveCamera(45, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  PlayBgm(21)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.HEROINE, 0, 1)
  PlaySe(41)
  WaitTime(1.5)
  SetMes(12)
  WaitTime(0.5)
  CharCameraMode(local1.LICIRU)
  MoveUnit(local1.LICIRU, 0.25, 0, 0.2, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 10, 1.5)
  WaitTime(2)
  SetMes(13)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, -0.1, 0, 0.1, true)
  WaitMoveUnit(local1.LICIRU)
  TurnToUnit(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(1)
  SetMes(19)
  WaitTime(0.5)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  local1.x, local1.y, local1.z = GetMidpoint(local1.LICIRU, 0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(20)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 15, 1)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  TurnToUnit(local1.HEROINE, 0)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(0, 17, 1)
  PlaySe(53)
  WaitTime(0.5)
  StopBgm(60)
  SetMes(23)
  WaitTime(0.5)
  PlayBgm(4)
  SetMes(24)
  WaitTime(0.5)
  MoveCamera(30, -0.15, 0, 0, true)
  MoveUnit(0, -0.15, 0, 0, true)
  WaitMoveUnit(0)
  SetUnitDir(id1, 0)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  MoveCamera(30, -0.1, 0, 0, true)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(26)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(0, 23, 1)
  PlaySe(53)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, RUCIFY)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 2, 1)
  WaitTime(0.5)
  SetMes(29)
  SetEventMoveSpeedRate(local1.LICIRU, 0.8)
  MoveUnit(local1.LICIRU, 1.2, 0, 0.3, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  TurnToUnit(0, local1.LICIRU)
  TurnToUnit(local1.HEROINE, local1.LICIRU)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.HEROINE)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  OffGameFlag(4000)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  OnGameFlag(14)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4001)
end
