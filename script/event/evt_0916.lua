ChangeMap(71, 0, 0)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 995-997
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 999-1005
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1007-1010
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  OnGameFlag(4000)
  LoadMesData("d0916.msg")
  local1.OTTAL = LoadUnit(20, 56, 0)
  local1.RUGERU = LoadUnit(20, 55, 0)
  local1.DK = LoadUnit(19, 81)
  if CheckGameFlag(2051) == true then
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  elseif CheckGameFlag(2052) == true then
    local1.UNITHERO = LoadUnit(21, 1, 1, 1)
  elseif CheckGameFlag(2053) == true then
    local1.UNITHERO = LoadUnit(21, 2, 1, 1)
  elseif CheckGameFlag(2054) == true then
    local1.UNITHERO = LoadUnit(21, 3, 1, 1)
  elseif CheckGameFlag(2055) == true then
    local1.UNITHERO = LoadUnit(21, 4, 1, 1)
  elseif CheckGameFlag(2056) == true then
    local1.UNITHERO = LoadUnit(21, 5, 1, 1)
  elseif CheckGameFlag(2057) == true then
    local1.UNITHERO = LoadUnit(21, 6, 1, 1)
  elseif CheckGameFlag(2058) == true then
    local1.UNITHERO = LoadUnit(21, 7, 1, 1)
  elseif CheckGameFlag(2059) == true then
    local1.UNITHERO = LoadUnit(21, 8, 1, 1)
  elseif CheckGameFlag(2060) == true then
    local1.UNITHERO = LoadUnit(21, 9, 1, 1)
  elseif CheckGameFlag(2061) == true then
    local1.UNITHERO = LoadUnit(21, 10, 1, 1)
  elseif CheckGameFlag(2062) == true then
    local1.UNITHERO = LoadUnit(21, 11, 1, 1)
  elseif CheckGameFlag(2063) == true then
    local1.UNITHERO = LoadUnit(21, 12, 1, 1)
  elseif CheckGameFlag(2064) == true then
    local1.UNITHERO = LoadUnit(21, 13, 1, 1)
  elseif CheckGameFlag(2065) == true then
    local1.UNITHERO = LoadUnit(21, 14, 1, 1)
  else
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  end
  SetUnitPos(0, 4.22, -0.5078, -0.98)
  SetUnitPos(local1.UNITHERO, 4.22, -1.0078, -0.98)
  SetUnitPos(local1.RUGERU, -0.73, 0.0078, -0.33)
  SetUnitPos(local1.OTTAL, 0, 0.0078, -0.5)
  SetUnitPos(local1.DK, -0.53, 0.0078, -0.13)
  SetUnitDir(local1.OTTAL, 0)
  SetUnitDir(local1.RUGERU, 1)
  SetUnitDir(local1.DK, 3)
  RegistTalkInfoL("ダークナイト ", "Dark Knight　", "Dark Knight　", local1.DK)
  RegistTalkInfoL("ルゲール ", "Lughill　", "Lughill　", local1.RUGERU)
  EventCameraMode()
  MoveCameraToUnit(local1.DK, 1)
  WaitFrame(1)
  StartEmotion(local1.RUGERU, 15, 96, false)
  Set2DEffect(true, 0)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  SetMesAsync(0)
  WaitMes()
  WaitTime(0.5)
  MoveCameraToUnit(local1.RUGERU, 20)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveCameraToUnit(local1.DK, 30)
  WaitMoveCamera()
  WaitFrame(30)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(local1.RUGERU)
  MoveCameraToUnit(local1.RUGERU, 10)
  PlaySe(398)
  SetUnitMotion(local1.DK, 3)
  SetUnitFixMotionFlag(local1.DK, false)
  WaitTime(0.4)
  ClearTalkInfoL("ルゲール ", "Lughill　", "Lughill　")
  Fadeout(true, false, 1, 1)
  WaitFade()
  SetMesAsync(3)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUGERU)
  CreateEffect(local1.x, local1.y + 0.3, local1.z, 2, 179)
  UnloadUnit(local1.RUGERU)
  Fadein(true, false, 30)
  WaitMes()
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  ClearTalkInfo()
  UnloadMesData()
  CharCameraMode(0)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera, 1)
  WaitFrame(1)
  Set2DEffect(false)
  UnloadUnit(local1.DK)
  UnloadUnit(local1.RUGERU)
  UnloadUnit(local1.OTTAL)
  ChangeScript("/script/event/evt_0917.lbn")
  return
end
