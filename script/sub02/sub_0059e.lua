Fadeout(true, true, 0, 60)
WaitFade()
MoveUnit(0, 0, 0, 0, true)
WaitMoveUnit(0)
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1005-1067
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

  local function GetMidpoint(unit1, unit2) -- lines 1071-1083
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1087-1109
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

  local function TurnToUnit(unit, target) -- lines 1111-1141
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

  local local6, local7, local8
  DispExtraCharacter(false)
  local1.HIROINE = LoadUnit(1, 19)
  local1.VISERUK = LoadUnit(3, 5)
  SetUnitPos(0, 0, 0.0078, 1.684)
  SetUnitPos(local1.HIROINE, -0.3, 0.0078, 1.884)
  SetUnitPos(local1.VISERUK, 0.3, 0.0078, 1.884)
  local1.BOSSa = LoadUnit(19, 36)
  local1.BOSSb = LoadUnit(19, 36)
  local1.BOSSc = LoadUnit(19, 36)
  local1.BOSSd = LoadUnit(19, 36)
  SetUnitAlpha(local1.BOSSa, 0, 0)
  SetUnitAlpha(local1.BOSSb, 0, 0)
  SetUnitAlpha(local1.BOSSc, 0, 0)
  SetUnitAlpha(local1.BOSSd, 0, 0)
  SetUnitPos(local1.BOSSa, 0, 0.0078, 0)
  SetUnitPos(local1.BOSSb, -0.6, 0.0078, 0.6)
  SetUnitPos(local1.BOSSc, 0.6, 0.0078, 0.6)
  SetUnitPos(local1.BOSSd, -0.4, 0.0078, -0.6)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HIROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetUnitDir(0, 4)
  SetUnitDir(local1.HIROINE, 3)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HIROINE, 2)
  SetUnitFixMotionFlag(local1.HIROINE, false)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  EventCameraMode()
  local6, local7, local8 = GetUnitPos(0)
  SetCameraPos(local6, local7, local8 + 0.1 + -0.25)
  LoadMesData("s0059.msg")
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  PlaySe(41)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.HIROINE, 0, 1)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  SetBgmVolume(127, 120)
  WaitTime(0.5)
  MoveCamera(30, 0, 0, -2, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitAlpha(local1.BOSSa, 1, 1)
  WaitFrame(10)
  PlaySe(530)
  SetUnitAlpha(local1.BOSSc, 1, 1)
  WaitFrame(10)
  SetUnitAlpha(local1.BOSSb, 1, 1)
  WaitFrame(10)
  SetUnitAlpha(local1.BOSSd, 1, 1)
  WaitTime(2)
  MoveCamera(45, 0, 0, 2, true)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(0.75)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.75)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  StartAutoEmotion(local1.VISERUK, 10, 1.5)
  PlaySe(55)
  WaitTime(0.75)
  SetUnitMotion(local1.VISERUK, 1)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitTime(0.75)
  WaitTime(2)
  local6, local7, local8 = GetUnitPos(local1.HIROINE)
  MoveCamera(30, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(46)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 0)
  SetUnitDir(0, 0)
  WaitTime(0.2)
  StartAutoEmotion(0, 1, 1)
  StartAutoEmotion(local1.VISERUK, 1, 1)
  PlaySe(54)
  WaitTime(1.5)
  MoveUnit(local1.HIROINE, -0.1, 0, -0.3, true)
  WaitMoveUnit(local1.HIROINE)
  SetUnitDir(local1.VISERUK, 3)
  SetUnitDir(0, 7)
  WaitFrame(10)
  SetUnitDir(local1.HIROINE, 2)
  WaitTime(0.5)
  SetBgmVolume(64, 120)
  local6, local7, local8 = GetUnitPos(local1.HIROINE)
  CreateEffect(local6, local7 + 2, local8, 2, 230)
  MoveCamera(30, 0.2, 0, -1.9, true)
  WaitMoveCamera()
  local6, local7, local8 = GetUnitPos(local1.BOSSa)
  CreateEffect(local6 - 0.3, local7, local8 - 0.3, 2, 217)
  WaitTime(0.5)
  local6, local7, local8 = GetUnitPos(local1.BOSSa)
  CreateEffect(local6 + 0.3, local7, local8 - 0.2, 2, 217)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  local6, local7, local8 = GetUnitPos(local1.BOSSa)
  CreateEffect(local6 - 0.3, local7, local8 + 0.4, 2, 217)
  CreateEffect(local6 + 0.3, local7, local8 + 0.3, 2, 217)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  PlaySe(30)
  WaitFrame(10)
  WaitTime(1)
  SetUnitMotion(local1.BOSSa, 8)
  SetUnitMotion(local1.BOSSb, 8)
  SetUnitMotion(local1.BOSSc, 8)
  SetUnitMotion(local1.BOSSd, 8)
  SetBgmVolume(0, 120)
  WaitTime(2)
  SetUnitAlpha(local1.BOSSa, 0, 1)
  SetUnitAlpha(local1.BOSSb, 0, 1)
  SetUnitAlpha(local1.BOSSc, 0, 1)
  SetUnitAlpha(local1.BOSSd, 0, 1)
  WaitTime(4)
  PlayBgm(5)
  SetFieldBgmNo(5)
  local6, local7, local8 = GetUnitPos(0)
  MoveCamera(30, local6, local7, local8 + -0.25)
  StartAutoEmotion(0, 0, 2)
  StartAutoEmotion(local1.VISERUK, 0, 2)
  SetUnitMotion(local1.HIROINE, 2)
  SetUnitFixMotionFlag(local1.HIROINE, false)
  SetUnitDir(0, 4)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(0, 7)
  SetMes(47)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 1)
  local6, local7, local8 = GetUnitPos(local1.VISERUK)
  MoveCamera(30, local6, local7, local8 + -0.25)
  ChangeCameraDist(110, 30)
  WaitMoveCamera()
  WaitTime(1)
  SetMes(48)
  WaitTime(0.5)
  local6, local7, local8 = GetMidpoint(local1.HIROINE, 0)
  MoveCamera(30, local6, local7, local8 + -0.25)
  ChangeCameraDist(130, 30)
  StartEmotion(0, 22)
  WaitTime(0.5)
  SetMes(49)
  EndEmotion(0)
  WaitTime(0.5)
  TurnToUnit(local1.HIROINE, 0)
  WaitTime(0.5)
  SetMes(50)
  WaitTime(1)
  StartEmotion(0, 22)
  WaitTime(0.5)
  SetMes(51)
  EndEmotion(0)
  WaitTime(0.5)
  SetUnitMotion(local1.HIROINE, 1)
  SetUnitFixMotionFlag(local1.HIROINE, false)
  WaitTime(0.5)
  StartAutoEmotion(local1.HIROINE, 1, 1)
  PlaySe(54)
  WaitTime(1)
  SetMes(52)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.4)
  SetEventMoveSpeedRate(local1.HIROINE, 0.5)
  MoveCamera(70, 0.15, 0, 0.4, true)
  MoveUnit(0, 0, 0, 0.7, true)
  WaitTime(0.3)
  StartEmotion(0, 22)
  WaitMoveUnit(0)
  SetMes(53)
  EndEmotion(0)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetMes(54)
  WaitTime(0.5)
  local6, local7, local8 = GetUnitPos(0)
  MoveUnit(local1.HIROINE, local6 - 0.15, local7, local8 - 0.2)
  WaitMoveUnit(local1.HIROINE)
  WaitTime(1)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetMes(55)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 0)
  WaitTime(0.5)
  SetMes(56)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.5)
  MoveUnit(0, -0.4, 0, 1, true)
  MoveUnit(local1.HIROINE, -0.4, 0, 1, true)
  WaitTime(2)
  StartAutoEmotion(local1.VISERUK, 10, 1.5)
  local6, local7, local8 = GetUnitPos(local1.VISERUK)
  MoveCamera(30, local6, local7, local8 + -0.25)
  ChangeCameraDist(110, 30)
  WaitTime(0.5)
  SetMes(57)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  local6, local7, local8 = GetUnitPos(0)
  SetUnitPos(0, local6, local7, local8 - 0.3)
  UnloadUnit(local1.HIROINE)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.BOSSa)
  UnloadUnit(local1.BOSSb)
  UnloadUnit(local1.BOSSc)
  UnloadUnit(local1.BOSSd)
  UnloadMesData()
  ClearTalkInfo()
  CharCameraMode(0)
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4001)
  OffGameFlag(4004)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(1940)
  SetMainQuestID(56)
  Fadein(true, true, 60)
  WaitFade()
end
