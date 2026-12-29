do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 993-1005
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    return local1.a, local1.b, local1.c
  end

  local function JumpUnit(unit, height) -- lines 1009-1031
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
    local1.x, local1.y, local1.z = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.x, local1.y + local1.py, local1.z)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function TurnToUnit(unit, target) -- lines 1033-1063
    local1.x1, local1.y, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y, local1.z2 = GetUnitPos(target)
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

  local1.camera = GetCameraDist()
  ChangeMap(32, 3, 0)
  SetBgmVolume(127, 120)
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(0, false)
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1, 0)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 4.6, 0.0078, -1.3)
  SetUnitPos(local1.LICIRU, 4.3, 0.0078, -0.9)
  SetUnitPos(local1.RUCIFY, 4.7, 0.0078, -0.9)
  SetUnitDir(0, 2)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetEventMoveSpeedRate(0, 0.2)
  EventCameraMode()
  SetCameraPos(4.6, 0.0078, -1.55)
  LoadMesData("d1001.msg")
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(0, -0.15, 0, 0, true)
  MoveCamera(50, -0.1, 0, 0, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitDir(0, 4)
  UnloadParts(0, 4)
  UnloadParts(0, 3)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.2)
  StartEmotion(0, 10)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.LICIRU)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.2)
  SetMes(3)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 10, 1.5)
  WaitTime(2)
  SetMes(4)
  WaitTime(1.5)
  SetMes(5)
  WaitTime(1)
  StartAutoEmotion(local1.LICIRU, 15, 1.5)
  WaitTime(2)
  SetMes(6)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(120, local1.x, local1.y, local1.z + -0.25)
  WaitTime(1)
  SetMes(7)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(8)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.2)
  TurnToUnit(0, local1.LICIRU)
  ShakeCamera(15, 0.5)
  SetMesAsync(9)
  WaitTime(0.2)
  local1.frm = 10
  MoveCamera(20, -0.1, 0, 0.1, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x01, local1.y, local1.z01 = GetUnitPos(local1.LICIRU)
  local1.x01 = local1.x01 - 0.1
  local1.z01 = local1.z01 + 0.1
  while local1.frm > 0 do
    local1.r = (10 - local1.frm) / 10
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(local1.LICIRU, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  StartAutoEmotion(local1.LICIRU, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(2)
  SetUnitDir(0, 4)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.3)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(12)
  WaitTime(1)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(2)
  SetMes(13)
  WaitTime(1)
  SetMes(14)
  WaitTime(1)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  ShakeCamera(15, 0.5)
  SetMes(15)
  WaitTime(0.5)
  ShakeCamera(30, 0.5)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(2)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(2)
  SetMes(17)
  WaitTime(1)
  SetMes(18)
  WaitTime(1)
  SetMes(19)
  WaitTime(0.5)
  SetUnitDir(0, 7)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(1)
  MoveCamera(30, -0.1, 0, 0.1, true)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(21)
  WaitTime(2)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitTime(1)
  SetMes(22)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 7)
  WaitTime(1)
  EndEmotion(local1.LICIRU)
  UnloadParts(local1.LICIRU, 4)
  UnloadParts(local1.LICIRU, 3)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local1.frm = 10
  MoveCamera(20, -0.11, 0, 0.11, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.x01, local1.y, local1.z01 = GetUnitPos(local1.LICIRU)
  local1.x01 = local1.x01 + 0.205
  local1.z01 = local1.z01 - 0.205
  while local1.frm > 0 do
    local1.r = (10 - local1.frm) / 10
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(local1.LICIRU, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  ShakeCamera(30, 0.5)
  PlaySe(30)
  Fadeout(true, false, 1, 1)
  WaitFrame(1)
  Fadein(true, false, 1)
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  local1.frm = 20
  local1.x00, local1.y00, local1.z00 = GetUnitPos(0)
  local1.x01, local1.y01, local1.z01 = 4.75, 0.0078, -1.45
  while local1.frm > 0 do
    local1.r = (20 - local1.frm) / 20
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    local1.z = local1.z + (local1.z01 - local1.z) * local1.r
    SetUnitPos(0, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitDir(0, 0)
  PlaySe(89)
  SetMes(23)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(40, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(2)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(2)
  SetMes(28)
  WaitTime(1)
  SetMes(29)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.LICIRU)
  MoveCamera(90, local1.x, local1.y, local1.z + -0.25)
  WaitTime(1)
  SetMes(31)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.LICIRU, 0.2)
  MoveUnit(local1.LICIRU, 0.1, 0, -0.2, true)
  MoveCamera(60, 0.1, 0, -0.1, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(34)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  MoveCamera(120, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.5)
  SetMes(36)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, -0.1, 0, -0.1, true)
  MoveCamera(60, -0.1, 0, -0.1, true)
  WaitMoveUnit(local1.LICIRU)
  WaitTime(1)
  SetMes(38)
  WaitTime(1)
  TurnToUnit(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(1)
  SetMes(40)
  WaitTime(1)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.3)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveCamera(120, local1.x + 0.2, local1.y, local1.z - 0.1 + -0.25)
  MoveUnit(local1.RUCIFY, 0.3, 0, -0.1, true)
  WaitTime(0.8)
  SetMes(43)
  WaitMoveUnit(local1.RUCIFY)
  TurnToUnit(local1.LICIRU, local1.RUCIFY)
  TurnToUnit(0, local1.RUCIFY)
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, 0)
  WaitTime(0.5)
  SetMes(44)
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetMidpoint(0, local1.RUCIFY)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25)
  WaitTime(0.2)
  SetMes(46)
  WaitTime(1.5)
  SetMes(47)
  WaitTime(1.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadMesData()
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  OffGameFlag(4000)
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  ChangeScript("/script/event/evt_1005.lbn")
  return
end
