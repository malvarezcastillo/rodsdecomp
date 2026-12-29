StopBgm(60)
Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 1003-1017
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local local3, local4, local5

  local function MoveCameraToUnit(unit, duration) -- lines 1023-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1033-1095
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

  PlayBgm(8)
  SetFieldBgmNo(8)
  LoadMesData("s0060g.msg")
  DispExtraCharacter(false)
  local1.LICIRU = LoadUnit(4, 19)
  local1.RUCIFY = LoadUnit(2, 1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  SetUnitPos(0, -8.5, 0.0078, -8)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.LICIRU, local3 + 0.3, local4, local5 + 0.3)
  SetUnitPos(local1.RUCIFY, local3 + 0.3, local4, local5 - 0.3)
  SetUnitDir(0, 0)
  SetUnitDir(local1.LICIRU, 3)
  SetUnitDir(local1.RUCIFY, 0)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local3, local4, local5 = GetUnitPos(0)
  SetCameraPos(local3, local4, local5 - 0.25)
  WaitTime(0.5)
  OnGameFlag(4001)
  OnGameFlag(4000)
  Fadein(true, false, 60)
  WaitFade()
  StartAutoEmotion(local1.RUCIFY, 5, 1)
  SetMes(0)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  SetMes(1)
  WaitTime(0.5)
  StartEmotion(local1.RUCIFY, 10, 96)
  EndEmotion(local1.RUCIFY)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  local1.HEROINE = LoadUnit(1, 32)
  local1.VISERUK = LoadUnit(3, 5)
  SetUnitPos(local1.HEROINE, -9.2991, 0.0078, -7.3054)
  SetUnitPos(local1.VISERUK, -9.1623, 0.0078, -7.1293999999999995)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.HEROINE, 2)
  MoveUnit(local1.VISERUK, 0.4, 0, -0.4, true)
  MoveUnit(local1.HEROINE, 0.4, 0, -0.4, true)
  SetMes(7)
  WaitTime(0.5)
  WaitMoveUnit(local1.VISERUK)
  SetUnitDir(0, 0)
  SetUnitDir(local1.LICIRU, 0)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 3)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 0)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 3)
  SetMes(15)
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, 1, 0, 2.4, true)
  MoveUnit(local1.RUCIFY, 1, 0, 2.2, true)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(2)
  SetMes(16)
  WaitTime(0.5)
  local3, local4, local5 = GetMidpoint(0, local1.VISERUK)
  MoveCamera(30, local3, local4, local5 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.VISERUK, 0.5)
  MoveUnit(0, 0.3, 0, 0, true)
  MoveUnit(local1.VISERUK, 0.3, 0, 0, true)
  local1.BOSSa = LoadUnit(19, 129)
  SetUnitAlpha(local1.BOSSa, 0, 0)
  SetUnitPos(local1.BOSSa, -8.6991, 0.0078, -8.2)
  WaitFrame(1)
  SetUnitAlpha(local1.BOSSa, 1, 1)
  WaitTime(1)
  SetMes(21)
  WaitTime(0.5)
  SetUnitDir(local1.HERO, 0)
  SetUnitDir(local1.VISERUK, 3)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  local1.magicA = CreateEffect(0.77, 0.5078, 13.36, 2, 23)
  PlaySe(514)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSSa)
  local1.magicB = CreateEffect(local1.x, local1.y, local1.z, 2, 3, true, 0.5)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  WaitUnitMotion(local1.HEROINE)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  DeleteEffect(local1.magicA)
  DeleteEffect(local1.magicB)
  local3, local4, local5 = GetUnitPos(local1.BOSSa)
  CreateEffect(local3, local4, local5, 2, 217)
  WaitTime(0.5)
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
  SetUnitAlpha(local1.BOSSa, 0, 0.5)
  WaitTime(1.5)
  SetMes(24)
  WaitTime(0.5)
  MoveUnit(local1.HERO, 1.3, 0, 1.3, true)
  MoveUnit(local1.HEROINE, 1.3, 0, 1.3, true)
  WaitMoveUnit(local1.HERO)
  WaitMoveUnit(local1.HEROINE)
  MoveCameraToUnit(local1.VISERUK, 30)
  SetUnitDir(local1.VISERUK, 1)
  StartAutoEmotion(local1.VISERUK, 10, 2)
  SetMes(25)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.BOSSa)
  DispExtraCharacter(true)
  local1.PT1 = GetWorkValue(1)
  local1.PT2 = GetWorkValue(2)
  PartyOut(1)
  PartyOut(2)
  PartyIn(1, local1.PT1)
  PartyIn(2, local1.PT2)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(1971)
  UnloadMesData()
  PlacePartyNearHero()
  ChangeScript("/script/sub02/sub_0060i.lbn")
  return
end
