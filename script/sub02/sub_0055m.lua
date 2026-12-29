OnGameFlag(1949)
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

  ChangeCameraDist(200, 1)
  WaitCameraDist()
  DispExtraCharacter(false)
  ChangeMap(32, 3, 0)
  local1.HEROINE = LoadUnit(20, 67)
  local1.GAILS = LoadUnit(20, 46)
  local1.FA = LoadUnit(20, 76)
  local1.x, local1.y, local1.z = 4.5, 0.0078, -1.6
  SetUnitPos(local1.HEROINE, local1.x, local1.y, local1.z)
  SetUnitPos(local1.FA, local1.x - 0.15, local1.y, local1.z + 0.1)
  SetUnitPos(local1.GAILS, local1.x + 0.2, local1.y, local1.z + 0.4)
  SetUnitDir(local1.FA, 1)
  SetUnitDir(local1.GAILS, 3)
  SetUnitDir(local1.HEROINE, 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("研究員", "Researcher　", "Researcher　", local1.GAILS)
  RegistTalkInfoL("冒険者", "Adventurer　", "Adventurer　", local1.FA)
  OnGameFlag(4000)
  Set2DEffect(true, 0)
  EventCameraMode()
  LoadMesData("s0055.msg")
  local1.a, local1.y, local1.c = GetUnitPos(local1.GAILS)
  local1.aa, local1.y, local1.cc = GetUnitPos(local1.FA)
  local1.ra = (local1.a + local1.aa) / 2
  local1.rc = (local1.c + local1.cc) / 2
  SetCameraPos(local1.ra, local1.y, local1.rc + -0.25 - 0.8)
  MoveCamera(210, local1.ra, local1.y, local1.rc + -0.25 - 0.1)
  ChangeCameraDist(130, 210)
  Fadein(true, false, 30)
  WaitFade()
  WaitCameraDist()
  WaitTime(0.5)
  SetMes(48)
  WaitTime(0.5)
  MoveCameraToUnit(local1.GAILS, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.GAILS, 15)
  SetMes(49)
  WaitTime(0.5)
  EndEmotion(local1.GAILS)
  MoveCamera(10, local1.ra, local1.y, local1.rc + -0.25 - 0.1)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(50)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 10)
  WaitTime(1.5)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.HEROINE, 180)
  ChangeCameraDist(100, 180)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.GAILS)
  UnloadUnit(local1.FA)
  UnloadMesData()
  ClearTalkInfo()
  Set2DEffect(false)
  ChangeScript("/script/sub02/sub_0055n.lbn")
  return
end
