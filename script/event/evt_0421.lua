do
  local local1 = {}
  local1.x, local1.y, local1.z = 0
  local local2 = {}

  local function GetMidpoint(unit1, unit2) -- lines 1003-1015
    local2.a, local2.b, local2.c = GetUnitPos(unit1)
    local2.aa, local2.bb, local2.cc = GetUnitPos(unit2)
    local2.ra = (local2.a + local2.aa) / 2
    local2.rb = (local2.b + local2.bb) / 2
    local2.rc = (local2.c + local2.cc) / 2
    return local2.ra, local2.rb, local2.rc
  end

  local function JumpUnit(unit, height) -- lines 1019-1041
    local2.t = {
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
    local2.cnt = 1
    local2.py = 0
    local2.jx, local2.jy, local2.jz = GetUnitOffset(unit)
    while local2.cnt < 22 do
      local2.py = local2.py + local2.t[local2.cnt] * 0.5 * height
      SetUnitOffset(unit, local2.jx, local2.jy + local2.py, local2.jz)
      local2.cnt = local2.cnt + 1
      WaitFrame(1)
    end
  end

  local function TurnToUnit(unit, target) -- lines 1043-1073
    local2.x1, local2.y1, local2.z1 = GetUnitPos(unit)
    local2.x2, local2.y2, local2.z2 = GetUnitPos(target)
    if local2.z1 <= local2.z2 then
      if local2.x1 <= local2.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local2.x1 <= local2.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  local2.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0421.msg")
  ChangeMap(2, 6, 0)
  DispExtraCharacter(false)
  local2.HEROINE = LoadUnit(20, 66)
  local2.RUCIFY = LoadUnit(2, 1)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local2.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local2.RUCIFY)
  EventCameraMode()
  SetUnitAlpha(0, 0, 0.016666666666666666)
  SetUnitAlpha(local2.HEROINE, 0, 0.016666666666666666)
  SetUnitAlpha(local2.RUCIFY, 0, 0.016666666666666666)
  SetUnitPos(local2.RUCIFY, -10.37, 0.0078, 11)
  SetUnitPos(0, -10.37, 0.0078, 11)
  SetUnitPos(local2.HEROINE, -10.37, -0.9922, 11)
  SetUnitDir(0, 1)
  SetUnitDir(local2.HEROINE, 1)
  SetUnitDir(local2.RUCIFY, 1)
  SetCameraPos(-10.37, 0.0078, 9.25)
  SetEventMoveSpeedRate(0, 0.4)
  SetEventMoveSpeedRate(local2.HEROINE, 0.3)
  SetEventMoveSpeedRate(local2.RUCIFY, 0.4)
  WaitTime(1)
  Fadein(true, false, 60)
  MoveCamera(180, -10.37, 0.0078, 10.75)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitAlpha(0, 1, 0.5)
  MoveUnit(0, -9.8, 0.0078, 11.2)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitPos(local2.HEROINE, -10.37, 0.0078, 11)
  SetUnitAlpha(local2.HEROINE, 1, 0.5)
  MoveUnit(local2.HEROINE, 0.25, 0, 0.05, true)
  WaitTime(0.7)
  SetUnitPos(local2.RUCIFY, -10.37, 0.0078, 11)
  SetUnitAlpha(local2.RUCIFY, 1, 0.5)
  MoveUnit(local2.RUCIFY, 0.1, 0, 0.5, true)
  SetUnitDir(0, 0)
  WaitMoveUnit(local2.RUCIFY)
  SetUnitDir(local2.RUCIFY, 2)
  WaitTime(1)
  local2.x, local2.y, local2.z = GetMidpoint(0, local2.RUCIFY)
  MoveCamera(40, local2.x, local2.y, local2.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(0, 36, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  TurnToUnit(local2.HEROINE, local2.RUCIFY)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  local2.x, local2.y, local2.z = GetUnitPos(0)
  MoveCamera(20, local2.x, local2.y, local2.z + -0.25)
  WaitFrame(10)
  TurnToUnit(local2.HEROINE, 0)
  WaitMoveCamera()
  WaitTime(0.25)
  MoveUnit(0, -0.1, 0, 0.1, true)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  local2.x, local2.y, local2.z = GetMidpoint(0, local2.RUCIFY)
  MoveCamera(30, local2.x, local2.y, local2.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local2.RUCIFY, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(0, 15, 1)
  MoveUnit(0, 0.1, 0, 0.1, true)
  MoveCamera(30, 0.05, 0, 0.05, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  PlaySe(55)
  WaitTime(2)
  local2.x, local2.y, local2.z = GetUnitPos(local2.RUCIFY)
  MoveCamera(30, local2.x, local2.y, local2.z + -0.25)
  WaitMoveCamera()
  TurnToUnit(local2.HEROINE, local2.RUCIFY)
  WaitTime(0.2)
  SetMes(8)
  WaitTime(0.5)
  local2.x, local2.y, local2.z = GetUnitPos(0)
  MoveCamera(30, local2.x, local2.y, local2.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(9)
  WaitTime(0.5)
  MoveUnit(0, -0.1, 0, 0.1, true)
  MoveCamera(30, -0.1, 0, 0.1, true)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  local2.x, local2.y, local2.z = GetMidpoint(local2.RUCIFY, 0)
  MoveCamera(30, local2.x, local2.y, local2.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetUnitMotion(local2.RUCIFY, 2)
  SetUnitFixMotionFlag(local2.RUCIFY, false)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(1)
  SetMes(14)
  SetBgmVolume(0, 120)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  SetMainQuestID(20)
  OffGameFlag(202)
  OnGameFlag(208)
  UnloadUnit(local2.HEROINE)
  UnloadUnit(local2.RUCIFY)
  ChangeCameraDist(local2.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(330)
  SetBgmVolume(127, 120)
  ChangeMap(92, 0, 0)
end
