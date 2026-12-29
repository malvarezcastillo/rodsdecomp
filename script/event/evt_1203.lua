do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function local2(arg1, arg2) -- lines 994-1000
    local1.a, local1.b, local1.c = GetUnitPos(arg1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function local3(arg3) -- lines 1002-1003
    local1.x, local1.y, local1.z = GetUnitPos(arg3)
  end

  local function local4(arg4, arg5) -- lines 1005-1007
    local1.a1, local1.b1, local1.c1 = GetUnitPos(arg4)
    MoveCamera(arg5, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function local5(arg6, arg7, arg8) -- lines 1009-1015
    local1.a, local1.b, local1.c = GetUnitPos(arg6)
    local1.aa, local1.bb, local1.cc = GetUnitPos(arg7)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(arg8, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function local6(arg9) -- lines 1017-1020
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(arg9)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  OnGameFlag(4001)
  OnGameFlag(4000)
  ChangeMap(12, 3, 0)
  LoadMesData("d0104.msg")
  local1.HEROINE = LoadUnit(20, 66)
  ChangeCameraDist(110, 1)
  WaitCameraDist()
  PartyIn(0, 0)
  local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  SetUnitPos(0, 2.365234, -1.007812, 1.615479)
  SetUnitPos(local1.UNITHERO, 2.365234, 0.007812, 1.615479)
  SetUnitPos(local1.HEROINE, 2.123779, 0.007812, 1.477783)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.HEROINE, 1)
  EventCameraMode()
  local5(local1.UNITHERO, local1.HEROINE, 1)
  WaitMoveCamera()
  Set2DEffect(true, 0)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.7)
  MoveCamera(60, -0.05, 0, 0.2, true)
  MoveUnit(local1.UNITHERO, -0.1, 0, 0.3, true)
  SetUnitDir(local1.UNITHERO, 3)
  SetMesAsync(13)
  WaitMoveUnit(local1.UNITHERO)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 3)
  WaitMes()
  WaitTime(0.5)
  local4(local1.HEROINE, 15)
  StartEmotion(local1.HEROINE, 0, 96, true)
  WaitTime(0.7)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  CharCameraMode(local1.HEROINE)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  MoveUnit(local1.HEROINE, 0.05, 0, 0.2, true)
  SetMes(14)
  WaitTime(0.5)
  local6(local1.HEROINE)
  local5(local1.UNITHERO, local1.HEROINE, 30)
  WaitMoveCamera()
  WaitTime(0.2)
  StartAutoEmotion(local1.UNITHERO, 17, 1, 96)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMesAsync(17)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitMes()
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadMesData()
  OffGameFlag(4000)
  ClearTalkInfo()
  UnloadUnit(local1.UNITHERO)
  UnloadUnit(local1.HEROINE)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  Set2DEffect(false)
  ChangeScript("/script/event/evt_1204.lbn")
  return
end
