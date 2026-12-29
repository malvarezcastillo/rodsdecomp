OnGameFlag(1949)
OnGameFlag(4015)
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 996-998
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1000-1006
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc - 0.1 + -0.25)
  end

  DispExtraCharacter(false)
  ChangeMap(10, 7, 0)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  DeleteAllEnemy()
  local1.VISERUK = LoadUnit(21, 5, 17, 3)
  local1.LARX = LoadUnit(21, 99)
  local1.x, local1.y, local1.z = -2.1045, 0.5078, 13.8459
  SetUnitMotion(local1.LARX, 8)
  SetUnitFixMotionFlag(local1.LARX, false)
  SetUnitPos(0, 0, -1, 0)
  SetUnitPos(local1.VISERUK, local1.x, local1.y, local1.z)
  SetUnitPos(local1.LARX, local1.x - 0.06, local1.y + 0.02, local1.z + 0.12)
  SetUnitDir(local1.VISERUK, 1)
  SetUnitDir(local1.LARX, 0)
  EventCameraMode()
  MoveCameraBetween(local1.VISERUK, local1.LARX, 1)
  SetUnitMotion(local1.VISERUK, 9)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK, 80)
  Set2DEffect(true, 0)
  LoadMesData("s0055.msg")
  ChangeCameraDist(100, 180)
  Fadein(true, false, 30)
  WaitFade()
  SetMes(35)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitCameraDist()
  Fadeout(true, false, 1, 30)
  WaitFade()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.LARX)
  Set2DEffect(false)
  ChangeScript("/script/sub02/sub_0055f.lbn")
  return
end
