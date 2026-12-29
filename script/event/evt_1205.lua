do
  local local1 = {}
  local1.fl = 0
  OffGameFlag(1941)
  if CheckGameFlag(422) == true then
    OffGameFlag(422)
    local1.fl = 1
  end
  ChangeMap(5, 0, 0)
  OnGameFlag(1941)
  if local1.fl == 1 then
    OnGameFlag(422)
  end
  DispExtraCharacter(false)

  local function GetMidpoint(unit1, unit2) -- lines 1012-1018
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d1205.msg")
  local1.HEROINE = LoadUnit(20, 66)
  if CheckGameFlag(2131) == true then
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  elseif CheckGameFlag(2132) == true then
    local1.UNITHERO = LoadUnit(21, 1, 1, 1)
  elseif CheckGameFlag(2133) == true then
    local1.UNITHERO = LoadUnit(21, 2, 1, 1)
  elseif CheckGameFlag(2134) == true then
    local1.UNITHERO = LoadUnit(21, 3, 1, 1)
  elseif CheckGameFlag(2135) == true then
    local1.UNITHERO = LoadUnit(21, 4, 1, 1)
  elseif CheckGameFlag(2136) == true then
    local1.UNITHERO = LoadUnit(21, 5, 1, 1)
  elseif CheckGameFlag(2137) == true then
    local1.UNITHERO = LoadUnit(21, 6, 1, 1)
  elseif CheckGameFlag(2138) == true then
    local1.UNITHERO = LoadUnit(21, 7, 1, 1)
  elseif CheckGameFlag(2139) == true then
    local1.UNITHERO = LoadUnit(21, 8, 1, 1)
  elseif CheckGameFlag(2140) == true then
    local1.UNITHERO = LoadUnit(21, 9, 1, 1)
  elseif CheckGameFlag(2141) == true then
    local1.UNITHERO = LoadUnit(21, 10, 1, 1)
  elseif CheckGameFlag(2142) == true then
    local1.UNITHERO = LoadUnit(21, 11, 1, 1)
  elseif CheckGameFlag(2143) == true then
    local1.UNITHERO = LoadUnit(21, 12, 1, 1)
  elseif CheckGameFlag(2144) == true then
    local1.UNITHERO = LoadUnit(21, 13, 1, 1)
  elseif CheckGameFlag(2145) == true then
    local1.UNITHERO = LoadUnit(21, 14, 1, 1)
  else
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  end
  SetUnitPos(0, -0.311768, -0.507812, -0.029785)
  SetUnitPos(local1.UNITHERO, -0.311768, 0.007812, -0.029785)
  SetUnitPos(local1.HEROINE, -0.540039, 0.007812, -0.149902)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.HEROINE, 1)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  EventCameraMode()
  local local3, local4, local5 = GetMidpoint(local1.UNITHERO, local1.HEROINE)
  SetCameraPos(local3, local4, local5 + -0.25)
  SetEventMoveSpeedRate(local1.UNITHERO, 0.4)
  Set2DEffect(true, 0)
  Fadein(true, false, 30)
  WaitFade()
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(2)
  SetUnitDir(local1.UNITHERO, 1)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 2)
  WaitTime(1)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 3)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 2)
  WaitTime(1)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 14)
  WaitUnitMotion(local1.HEROINE)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(28)
  WaitTime(1)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadMesData()
  OffGameFlag(4000)
  ClearTalkInfo()
  UnloadUnit(local1.HEROINE)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  Set2DEffect(false)
  DispExtraCharacter(true)
  ChangeScript("/script/event/evt_1201.lbn")
  return
end
