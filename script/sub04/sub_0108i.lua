SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function local2() -- lines 1009-1071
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

  local function local3(arg1, arg2) -- lines 1079-1083
    local1.a1, local1.b1, local1.c1 = GetUnitPos(arg1)
    MoveCamera(arg2, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function local4(arg3, arg4, arg5) -- lines 1087-1099
    local1.a, local1.b, local1.c = GetUnitPos(arg3)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg4)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(arg5, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function local5(arg6) -- lines 1103-1109
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(arg6)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function local6(arg7, arg8, arg9, arg10) -- lines 1113-1149
    SetUnitMotion(arg7, 0)
    SetUnitFixMotionFlag(arg7, false)
    local1.a, local1.b, local1.c = GetUnitPos(arg7)
    local1.cnt = arg10
    while local1.cnt > 0 do
      local1.a = local1.a + arg8 / arg10
      local1.c = local1.c + arg9 / arg10
      SetUnitPos(arg7, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitMotion(arg7, 1)
    SetUnitFixMotionFlag(arg7, false)
  end

  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("s0108i.msg")
  local1.BOSS = LoadUnit(19, 65)
  local1.MER = LoadUnit(21, 6, 15, 5)
  LoadParts(local1.MER, 6, 2)
  local1.x, local1.y, local1.z = 4.5, 0.5078, -10.2
  SetUnitPos(0, local1.x - 1.6, local1.y, local1.z + 1)
  SetUnitPos(local1.MER, local1.x, local1.y, local1.z)
  SetUnitPos(local1.BOSS, local1.x - 0.6, local1.y, local1.z + 0.6)
  SetUnitDir(local1.MER, 0)
  SetUnitDir(local1.BOSS, 2)
  SetUnitDir(0, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("商人", "Merchant　", "Merchant　", local1.MER)
  SetUnitScriptFile(local1.BOSS, "/script/sub04/sub_0108j.lbn")
  EventCameraMode()
  SetEventMoveSpeedRate(local1.BOSS, 0.3)
  local5(0)
  WaitMoveCamera()
  Fadein(true, false, 60)
  StopBgm(60)
  WaitFade()
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  local4(local1.MER, local1.BOSS, 30)
  StartEmotion(local1.MER, 15)
  WaitMoveCamera()
  WaitFrame(20)
  PlayBgm(27)
  SetFieldBgmNo(27)
  local6(local1.MER, 0.1, -0.1, 30)
  WaitTime(0.5)
  MoveUnit(local1.BOSS, 0.4, 0, -0.4, true)
  WaitTime(0.8)
  local3(0, 30)
  SetMes(1)
  WaitTime(0.5)
  WaitMoveCamera()
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  EndEmotion(local1.MER)
  UnloadUnit(local1.MER)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  HideParty(1, false)
  HideParty(2, false)
  local2()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  SetEventMoveSpeedRate(local1.BOSS, 1)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
