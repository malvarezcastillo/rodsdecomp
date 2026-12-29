do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 997-1009
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1013-1035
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

  local function TurnToUnit(unit, target) -- lines 1037-1067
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

  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HIROINE = LoadUnit(20, 66)
  VISERUK = LoadUnit(3, 5, 0)
  SHONIN = LoadUnit(21, 6, 7, 2)
  SetUnitPos(0, 0, 0.0078, -14.3)
  SetUnitPos(HIROINE, 0, 0.0078, -14.3)
  SetUnitPos(VISERUK, 0, 0.0078, -14.3)
  SetUnitPos(SHONIN, -0.5, 0.0078, -12.7)
  SetUnitAlpha(0, 0, 0)
  SetUnitAlpha(HIROINE, 0, 0)
  SetUnitAlpha(VISERUK, 0, 0)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(HIROINE, 0.5)
  SetEventMoveSpeedRate(VISERUK, 0.5)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", HIROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", VISERUK)
  RegistTalkInfoL("モロクの商人", "Moroccan Merchant　", "Moroccan Merchant　", SHONIN)
  EventCameraMode()
  SetCameraPos(-0.0171, 0.0078, -14.3)
  LoadMesData("s0059.msg")
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  MoveUnit(0, 0.0169, 0.0078, -13.8361)
  SetUnitAlpha(0, 1, 1)
  WaitTime(0.5)
  MoveUnit(VISERUK, 0.3015, 0.0078, -13.6623)
  SetUnitAlpha(VISERUK, 1, 1)
  WaitTime(0.5)
  MoveUnit(HIROINE, -0.226, 0.0078, -14.0923)
  SetUnitAlpha(HIROINE, 1, 1)
  WaitMoveUnit(VISERUK)
  WaitTime(0.5)
  x, y, z = GetUnitPos(VISERUK)
  MoveCamera(30, x, y, z + -0.25 - 0.05)
  WaitMoveCamera()
  WaitTime(0.2)
  StartEmotion(VISERUK, 10)
  WaitTime(2)
  SetMes(21)
  WaitTime(0.5)
  x, y, z = GetUnitPos(VISERUK)
  MoveUnit(SHONIN, x - 0.15, y, z + 0.3)
  WaitMoveUnit(SHONIN)
  MoveCamera(30, -0.15, 0, 0.3, true)
  SetUnitDir(HIROINE, 1)
  SetUnitDir(0, 1)
  WaitTime(0.7)
  SetMes(22)
  WaitTime(1)
  StartAutoEmotion(SHONIN, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(88)
  EndEmotion(VISERUK)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  TurnToUnit(VISERUK, SHONIN)
  x, y, z = GetMidpoint(SHONIN, VISERUK)
  MoveCamera(20, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  x, y, z = GetUnitPos(VISERUK)
  MoveCamera(30, x, y, z + -0.25)
  SetUnitDir(VISERUK, 1)
  WaitTime(0.5)
  SetUnitDir(VISERUK, 2)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  TurnToUnit(VISERUK, SHONIN)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  SetEventMoveSpeedRate(SHONIN, 0.5)
  MoveUnit(SHONIN, -0.5, 0, 1, true)
  WaitTime(2.5)
  SetUnitDir(VISERUK, 3)
  WaitTime(0.2)
  x, y, z = GetMidpoint(0, VISERUK)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(32)
  WaitTime(0.8)
  SetMes(33)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  SetMes(38)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetMes(89)
  WaitTime(0.5)
  x, y, z = GetUnitPos(HIROINE)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetUnitMotion(HIROINE, 6)
  SetUnitFixMotionFlag(HIROINE, false)
  SetMes(40)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  x, y, z = GetMidpoint(0, VISERUK)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(41)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadUnit(HIROINE)
  UnloadUnit(VISERUK)
  UnloadUnit(SHONIN)
  UnloadMesData()
  ClearTalkInfo()
  OnGameFlag(1934)
  SetMainQuestID(55)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  ChangeMap(91, 0, 0)
end
