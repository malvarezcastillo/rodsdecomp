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

  ChangeMap(5, 0, 0)
  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(4) ~= -1 then
    UnloadUnit(SearchUnitID(4))
  end
  if SearchUnitID(2) ~= -1 then
    UnloadUnit(SearchUnitID(2))
  end
  if SearchUnitID(3) ~= -1 then
    UnloadUnit(SearchUnitID(3))
  end
  if SearchUnitID(1) ~= -1 then
    UnloadUnit(SearchUnitID(1))
  end
  if SearchUnitID(20, GetGuildKafra()) ~= -1 then
    UnloadUnit(SearchUnitID(20, GetGuildKafra()))
  end
  local1.camera = GetCameraDist()
  WaitCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  local1.HIROINE = LoadUnit(1, 66)
  local1.VISERUK = LoadUnit(3, 5, 0)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19, 0)
  local1.SHONIN = LoadUnit(21, 6, 7, 2)
  SetUnitPos(0, 0.1, 0.0078, -0.1)
  SetUnitPos(local1.VISERUK, -0.05, 0.0078, -0.55)
  SetUnitPos(local1.RUCIFY, -0.2, 0.0078, -0.1)
  SetUnitPos(local1.HIROINE, 0.25, 0.0078, -0.5)
  SetUnitPos(local1.LICIRU, -0.35, 0.0078, -0.5)
  SetUnitPos(local1.SHONIN, 0.4787, 0.0078, 1.217)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HIROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("モロクの商人", "Moroccan Merchant　", "Moroccan Merchant　", local1.SHONIN)
  SetUnitDir(0, 3)
  SetUnitDir(local1.HIROINE, 1)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.VISERUK, 1)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.SHONIN, 3)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.VISERUK, 0.5)
  EventCameraMode()
  x, y, z = GetUnitPos(local1.SHONIN)
  SetCameraPos(x - 0.2, y, z - 0.2 + -0.25)
  LoadMesData("s0059.msg")
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  x, y, z = GetUnitPos(local1.VISERUK)
  MoveCamera(30, x, y, z + 0.3 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  PlaySe(41)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.HIROINE, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  SetUnitDir(0, 1)
  SetUnitDir(local1.HIROINE, 1)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.VISERUK, 1)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(1)
  x, y, z = GetUnitPos(local1.SHONIN)
  MoveCamera(30, x - 0.2, y, z - 0.2 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(86)
  WaitTime(0.5)
  x, y, z = GetUnitPos(local1.VISERUK)
  MoveCamera(30, x, y, z + 0.3 + -0.25)
  MoveUnit(0, 0.3, 0, 0, true)
  MoveUnit(local1.VISERUK, 0.05, 0, 0.3, true)
  WaitMoveUnit(0)
  SetUnitDir(0, 0)
  WaitMoveUnit(local1.VISERUK)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(1)
  x, y, z = GetUnitPos(local1.VISERUK)
  MoveUnit(local1.SHONIN, x + 0.1, y, z + 0.3)
  WaitMoveUnit(local1.SHONIN)
  SetUnitDir(local1.HIROINE, 0)
  SetUnitDir(0, 7)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  x, y, z = GetMidpoint(local1.VISERUK, local1.SHONIN)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.VISERUK, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  StartEmotion(local1.SHONIN, 15)
  SetMes(4)
  EndEmotion(local1.SHONIN)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.VISERUK, 0.2)
  MoveCamera(40, -0.1, 0, -0.1, true)
  MoveUnit(local1.VISERUK, -0.05, 0, -0.2, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  x, y, z = GetMidpoint(local1.VISERUK, 0)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(6)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 1)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  SetMes(8)
  WaitTime(0.5)
  x, y, z = GetMidpoint(local1.HIROINE, local1.VISERUK)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  TurnToUnit(local1.VISERUK, local1.HIROINE)
  WaitTime(0.2)
  SetMes(9)
  WaitTime(0.5)
  x, y, z = GetMidpoint(0, local1.VISERUK)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  TurnToUnit(local1.VISERUK, 0)
  WaitTime(0.2)
  SetMes(87)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  x, y, z = GetMidpoint(local1.LICIRU, local1.RUCIFY)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.RUCIFY, 22, 1)
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 22, 1)
  SetMes(12)
  WaitTime(0.5)
  TurnToUnit(local1.HIROINE, 0)
  SetUnitDir(local1.SHONIN, 2)
  x, y, z = GetMidpoint(local1.HIROINE, 0)
  MoveCamera(30, x - 0.15, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(13)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  StartEmotion(0, 15)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(1)
  EndEmotion(0)
  SetUnitDir(local1.SHONIN, 3)
  x, y, z = GetMidpoint(local1.VISERUK, local1.SHONIN)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  MoveUnit(local1.SHONIN, 0.4787, 0.0078, 1.217)
  WaitTime(2)
  x, y, z = GetMidpoint(local1.RUCIFY, local1.LICIRU)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  TurnToUnit(0, local1.VISERUK)
  x, y, z = GetMidpoint(0, local1.VISERUK)
  MoveCamera(30, x, y, z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(19)
  WaitTime(0.8)
  SetMes(20)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadUnit(local1.HIROINE)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.SHONIN)
  UnloadMesData()
  ClearTalkInfo()
  OnGameFlag(1933)
  SetMainQuestID(54)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PartyOut(1)
  PartyOut(2)
  PartyIn(1, 1)
  PartyIn(2, 3)
  ChangeMap(5, 0, 0)
  Fadein(true, true, 60)
  WaitFade()
end
