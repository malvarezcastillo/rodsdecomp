Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 1001-1013
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1017-1039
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

  local function TurnToUnit(unit, target) -- lines 1041-1071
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

  local1.camera = GetCameraDist()
  local local5, local6, local7
  WaitCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 0, 0.0078, 0)
  SetUnitPos(local1.RUCIFY, -0.5, 0.0078, -0.2)
  SetUnitPos(local1.LICIRU, -0.2, 0.0078, 0.3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitMotion(0, 2)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitDir(0, 3)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.LICIRU, 3)
  EventCameraMode()
  local5, local6, local7 = GetMidpoint(0, local1.RUCIFY)
  SetCameraPos(local5, local6 + 0.05, local7)
  LoadMesData("s0031.msg")
  Fadein(true, false, 60)
  WaitFade()
  SetMes(11)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 7, 1.5)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(0)
  MoveCamera(90, local5, local6, local7 + -0.25)
  WaitTime(0.75)
  SetMes(13)
  WaitMoveCamera()
  WaitTime(0.5)
  PlaySe(543)
  ShakeCamera(30, 0.3)
  WaitShakeCamera()
  SetUnitMotion(0, 1)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  PlaySe(41)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  WaitTime(1.5)
  PlaySe(543)
  ShakeCamera(30, 0.3)
  WaitShakeCamera()
  WaitTime(0.5)
  SetUnitDir(0, 2)
  SetUnitDir(local1.RUCIFY, 3)
  WaitTime(0.5)
  local5, local6, local7 = GetUnitPos(local1.LICIRU)
  MoveCamera(60, local5, local6, local7 + -0.25)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  PlaySe(543)
  ShakeCamera(30, 0.3)
  WaitShakeCamera()
  WaitTime(0.5)
  local5, local6, local7 = GetMidpoint(local1.RUCIFY, 0)
  MoveCamera(40, local5, local6, local7 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(16)
  WaitTime(0.5)
  PlaySe(543)
  ShakeCamera(-1, 0.3)
  StartEmotion(0, 15)
  StartEmotion(local1.LICIRU, 15)
  StartEmotion(local1.RUCIFY, 15)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  ChangeCameraDist(190, 60)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  WaitTime(0.5)
  SetCameraPos(-20, 0, 0)
  Fadein(true, false, 1)
  WaitFade()
  PlaySe(131, 90)
  WaitTime(0.8)
  PlaySe(131, 30)
  ShakeCamera(-1, 0.2)
  WaitTime(0.3)
  PlaySe(131, 60)
  WaitTime(0.5)
  PlaySe(131)
  WaitTime(1)
  SetMes(19)
  SetBgmVolume(0, 90)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  ShakeCamera(0, 0)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadMesData()
  ClearTalkInfo()
  OffGameFlag(4001)
  OffGameFlag(4004)
  OffGameFlag(4000)
  OffGameFlag(4007)
  OnGameFlag(1918)
  SetMainQuestID(67)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  ChangeScript("/script/sub01/sub_0031c.lbn")
  return
end
