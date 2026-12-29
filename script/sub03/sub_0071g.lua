Fadeout(true, true, 0, 60)
WaitFade()
PartyIn(0, 0)
do
  local local1 = {}
  local local2, local3, local4

  local function local5() -- lines 1009-1071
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

  local function local6(arg1, arg2) -- lines 1077-1081
    local1.a, local1.b, local1.c = GetUnitPos(arg1)
    MoveCamera(arg2, local1.a, local1.b, local1.c + -0.25)
  end

  local function local7(arg3, arg4, arg5) -- lines 1085-1097
    local1.a, local1.b, local1.c = GetUnitPos(arg3)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg4)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(arg5, local1.a, local1.b, local1.c + -0.25)
  end

  local function local8(arg6, arg7, arg8, arg9) -- lines 1101-1139
    SetUnitMotion(arg6, 0)
    SetUnitFixMotionFlag(arg6, false)
    local1.a, local1.b, local1.c = GetUnitPos(arg6)
    local1.cnt = arg9
    while local1.cnt > 0 do
      local1.a = local1.a + arg7 / arg9
      local1.c = local1.c + arg8 / arg9
      SetUnitPos(arg6, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitMotion(arg6, 1)
    SetUnitFixMotionFlag(arg6, false)
  end

  LoadMesData("s0071g.msg")
  DispExtraCharacter(false)
  DeleteAllEnemy()
  local1.PTR_NUM = 1
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true then
    local1.PTR_NUM = 1
  else
    local1.PTR_NUM = 2
  end
  local1.CHR_ID = GetChrType(local1.PTR_NUM)
  local1.PARTNER = LoadUnit(local1.CHR_ID, 0)
  local1.UNITNAME = GetUnitName(local1.PTR_NUM)
  SetUnitNameID(local1.PTR_NUM)
  RegistTalkInfoL(local1.UNITNAME, local1.UNITNAME, local1.UNITNAME, local1.PARTNER)
  local1.PERSON = GetPerson(local1.PTR_NUM) + 1
  local1.SEX = GetChrSex(local1.PTR_NUM)

  local function local9(arg10) -- lines 1195-1207
    local1.NUM = arg10 - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  if GetChrType(1) ~= -1 then
    SetUnitDisp(1, false)
  end
  if GetChrType(2) ~= -1 then
    SetUnitDisp(2, false)
  end
  local1.BOSSa = LoadUnit(19, 50)
  SetUnitScriptFile(local1.BOSSa, "/script/sub03/sub_0071h.lbn")
  SetEventMoveSpeedRate(local1.BOSSa, 0.6)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local1.NOV = LoadUnit(21, 17, 26, 13, 0)
  local1.x, local1.y, local1.z = -13, 0.0078, 2.05
  SetUnitPos(local1.BOSSa, local1.x + 0, local1.y, local1.z + 0)
  SetUnitPos(local1.NOV, local1.x - 0.4, local1.y, local1.z - 0.4)
  SetUnitPos(0, local1.x + 0.9 + 0.1, local1.y, local1.z + 0.9 - 0.1)
  SetUnitPos(local1.PARTNER, local1.x + 0.9 - 0.1, local1.y, local1.z + 0.9 + 0.1)
  SetUnitDir(local1.BOSSa, 3)
  SetUnitDir(local1.NOV, 1)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  SetCameraPos(local1.x - 0.1, local1.y, local1.z - 0.25 - 0.1)
  PlayBgm(27)
  SetFieldBgmNo(27)
  StartEmotion(local1.NOV, 15)
  Fadein(true, false, 60)
  WaitFade()
  SetUnitMotion(local1.BOSSa, 3)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  PlaySe(72)
  CreateEffect(local1.x - 0.2, local1.y, local1.z - 0.4, 2, 55)
  CreateEffect(local1.x - 0.4, local1.y, local1.z - 0.2, 2, 55)
  WaitTime(0.3)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 30)
  local8(local1.NOV, -0.1, -0.1, 45)
  WaitTime(0.5)
  WaitTime(0.5)
  local7(0, local1.PARTNER, 15)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(0)
  WaitTime(0.5)
  local6(local1.BOSSa, 15)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitDir(local1.BOSSa, 1)
  StartAutoEmotion(local1.BOSSa, 0, 1, 110, true)
  WaitTime(1)
  WaitTime(0.3)
  StartEmotion(local1.BOSSa, 7, 110)
  SetUnitMotion(local1.BOSSa, 3)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  PlaySe(72)
  CreateEffect(local1.x + 0.3, local1.y, local1.z + 0.5, 2, 55)
  CreateEffect(local1.x + 0.5, local1.y, local1.z + 0.3, 2, 55)
  WaitTime(0.3)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 30)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  local7(0, local1.PARTNER, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  EndEmotion(local1.BOSSa)
  SetMes(1)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.PARTNER, 2)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  SetMes(2)
  WaitTime(0.5)
  local9(3)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.PARTNER, 1)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  UnloadUnit(local1.PARTNER)
  ClearTalkInfo()
  DispExtraCharacter(true)
  if GetChrType(1) ~= -1 then
    SetUnitDisp(1, true)
  end
  if GetChrType(2) ~= -1 then
    SetUnitDisp(2, true)
  end
  HideParty(1, true)
  HideParty(2, true)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadUnit(local1.NOV)
  UnloadMesData()
  local5()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
