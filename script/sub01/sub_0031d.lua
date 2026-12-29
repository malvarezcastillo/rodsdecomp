ChangeMap(79, 0, 0)
DispExtraCharacter(false)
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

  local function GetMidpoint(unit1, unit2) -- lines 1069-1081
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function JumpUnit(unit, height) -- lines 1085-1107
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

  local function TurnToUnit(unit, target) -- lines 1109-1139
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
  local1.camera = GetCameraDist()
  WaitCameraDist()
  ChangeCameraDist(110, 1)
  WaitCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  local1.JISAN = LoadUnit(20, 53)
  local1.HERO = LoadUnit(0, 1)
  SetUnitPos(0, 11.2, 0.0078, -0.9)
  SetUnitPos(local1.HERO, 1.2, 0.0078, -0.9)
  SetUnitPos(local1.RUCIFY, 0.74, 0.0078, -0.15)
  SetUnitPos(local1.LICIRU, 1.69, 0.0078, 0.54)
  SetUnitPos(local1.JISAN, -0.2, 0.0078, -2.5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.HERO)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("老人", "Old Man　", "Old Man　", local1.JISAN)
  EventCameraMode()
  local6, local7, local8 = GetUnitPos(local1.HERO)
  SetCameraPos(local6, local7, local8 + -0.25)
  LoadMesData("s0031.msg")
  SetUnitMotion(local1.HERO, 8)
  SetUnitFixMotionFlag(local1.HERO, false)
  SetUnitMotion(local1.RUCIFY, 9)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.LICIRU, 8)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitDir(local1.HERO, 1)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.JISAN, 1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HERO)
  local1.ef = CreateEffect(local1.x + 0.3, local1.y, local1.z - 0.3, 2, 260, true)
  local1.ef2 = CreateEffect(local1.x - 0.5, local1.y, local1.z + 0.3, 2, 260, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  local1.ef3 = CreateEffect(local1.x + 0.5, local1.y, local1.z, 2, 260, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.ef4 = CreateEffect(local1.x - 0.5, local1.y, local1.z + 0.3, 2, 260, true)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  PlaySe(41)
  StartAutoEmotion(local1.HERO, 0, 1, 60, false, -90)
  WaitTime(1.5)
  ClearTalkInfo("<HERO>")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.HERO, 60, -250)
  SetMes(22)
  WaitTime(1)
  SetUnitMotion(local1.HERO, 9)
  SetUnitFixMotionFlag(local1.HERO, false)
  ClearTalkInfo("<HERO>")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.HERO, 80)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(local1.HERO, 1)
  SetMes(23)
  WaitTime(0.5)
  SetUnitMotion(local1.HERO, 1)
  ClearTalkInfo("<HERO>")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.HERO)
  SetUnitFixMotionFlag(local1.HERO, false)
  WaitTime(0.5)
  SetMes(24)
  ChangeCameraDist(130, 30)
  WaitTime(0.3)
  SetUnitDir(local1.HERO, 2)
  WaitTime(0.3)
  SetUnitDir(local1.HERO, 3)
  WaitTime(0.3)
  SetUnitDir(local1.HERO, 0)
  WaitTime(0.8)
  PlaySe(41)
  StartAutoEmotion(local1.HERO, 0, 1)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.HERO, 0.5)
  local6, local7, local8 = GetUnitPos(local1.RUCIFY)
  MoveCamera(120, local6 + 0.1, local7, local8 - 0.1 + -0.25)
  MoveUnit(local1.HERO, local6 + 0.2, local7, local8 - 0.2)
  WaitMoveUnit(local1.HERO)
  WaitTime(0.2)
  ClearTalkInfo("ルシフィ ")
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY, 80)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  ClearTalkInfo("ルシフィ ")
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetMes(26)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 0)
  WaitTime(0.5)
  SetUnitDir(local1.HERO, 3)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.3)
  PlaySe(41)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  StartAutoEmotion(local1.HERO, 0, 1)
  TurnToUnit(local1.HERO, local1.LICIRU)
  TurnToUnit(local1.RUCIFY, local1.LICIRU)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 41, 60, false, -15)
  local6, local7, local8 = GetUnitPos(local1.LICIRU)
  MoveCamera(30, local6, local7 + 0.08, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(28)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.RUCIFY, 0.7)
  SetEventMoveSpeedRate(local1.HERO, 0.7)
  local6, local7, local8 = GetUnitPos(local1.LICIRU)
  MoveUnit(local1.HERO, local6 - 0.2, local7, -0.4 + local8)
  MoveUnit(local1.RUCIFY, local6 - 0.4, local7, -0.2 + local8)
  SetMes(29)
  WaitTime(0.5)
  local6, local7, local8 = GetMidpoint(local1.RUCIFY, local1.LICIRU)
  MoveCamera(30, local6, local7 + 0.02, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(30)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  WaitTime(1)
  StartAutoEmotion(local1.LICIRU, 10, 1.5, 60, false, -15)
  WaitTime(2)
  SetUnitMotion(local1.LICIRU, 9)
  ClearTalkInfo("リーシル ")
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU, 80)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  StartAutoEmotion(local1.HERO, 5, 1)
  PlaySe(55)
  SetUnitMotion(local1.LICIRU, 9)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetMes(32)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 1)
  ClearTalkInfo("リーシル ")
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  WaitTime(1)
  SetUnitDir(local1.RUCIFY, 0)
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  SetUnitDir(local1.HERO, 0)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  WaitTime(0.5)
  StartAutoEmotion(local1.RUCIFY, 29, 1)
  WaitTime(2)
  SetMes(35)
  WaitTime(0.5)
  StartAutoEmotion(local1.HERO, 1, 1)
  StartAutoEmotion(local1.LICIRU, 1, 1)
  StartAutoEmotion(local1.RUCIFY, 1, 1)
  SetUnitDir(local1.HERO, 3)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.RUCIFY, 3)
  PlaySe(54)
  TurnToUnit(local1.HERO, local1.JISAN)
  TurnToUnit(local1.RUCIFY, local1.JISAN)
  WaitTime(1)
  MoveCamera(30, 0, 0.0078, -2.778)
  WaitMoveCamera()
  WaitTime(1.5)
  local6, local7, local8 = GetUnitPos(local1.HERO)
  MoveCamera(30, local6, local7, local8)
  WaitMoveCamera()
  WaitTime(0.5)
  TurnToUnit(local1.RUCIFY, local1.HERO)
  SetMes(36)
  WaitTime(0.5)
  TurnToUnit(local1.HERO, local1.RUCIFY)
  StartAutoEmotion(local1.HERO, 29, 1)
  StartAutoEmotion(local1.LICIRU, 29, 1)
  WaitTime(2)
  local6, local7, local8 = GetUnitPos(local1.JISAN)
  MoveCamera(20, local6 + 0.2, local7, local8 + 0.2 + -0.25)
  MoveUnit(local1.HERO, local6 + 0.35, local7, local8 + 0.4)
  MoveUnit(local1.LICIRU, local6 + 0.2, local7, local8 + 0.2)
  MoveUnit(local1.RUCIFY, local6 + 0.5, local7, local8 + 0.3)
  WaitMoveUnit(local1.RUCIFY)
  SetMes(37)
  WaitTime(0.5)
  DeleteEffect(local1.ef)
  DeleteEffect(local1.ef2)
  DeleteEffect(local1.ef3)
  DeleteEffect(local1.ef4)
  SetMes(38)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  local6, local7, local8 = GetMidpoint(local1.RUCIFY, local1.JISAN)
  MoveCamera(30, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(40)
  WaitTime(0.5)
  MoveCamera(30, -0.1, 0, -0.1, true)
  WaitTime(0.2)
  SetMes(41)
  WaitTime(0.5)
  local6, local7, local8 = GetUnitPos(local1.HERO)
  MoveCamera(30, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  SetMes(42)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, local1.HERO)
  WaitTime(0.5)
  SetMes(43)
  WaitTime(0.5)
  local6, local7, local8 = GetUnitPos(local1.JISAN)
  MoveCamera(30, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  StartAutoEmotion(local1.JISAN, 22, 1)
  WaitTime(0.5)
  SetMes(44)
  WaitTime(0.5)
  TurnToUnit(local1.LICIRU, local1.JISAN)
  PlaySe(41)
  StartAutoEmotion(local1.HERO, 0, 1)
  WaitTime(1.5)
  StartAutoEmotion(local1.JISAN, 22, 1)
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  local6, local7, local8 = GetUnitPos(local1.HERO)
  MoveCamera(30, local6, local7, local8 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.HERO, 2, 1)
  WaitTime(0.5)
  SetMes(46)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  local6, local7, local8 = GetUnitPos(local1.HERO)
  UnloadUnit(local1.HERO)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.JISAN)
  SetUnitPos(0, local6, local7, local8)
  UnloadMesData()
  ClearTalkInfo()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  DispExtraCharacter(true)
  Fadein(true, true, 60)
  WaitFade()
end
