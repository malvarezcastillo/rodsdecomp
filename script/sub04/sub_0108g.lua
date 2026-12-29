Fadeout(true, true, 0, 60)
WaitFade()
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
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1008-1011
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("s0108g.msg")
  EventCameraMode()
  DispExtraCharacter(false)
  local1.NPC = SearchUnitID(20, 10)
  SetUnitDisp(local1.NPC, true)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("商人", "Merchant　", "Merchant　", local1.NPC)
  local1.x, local1.y, local1.z = GetUnitPos(local1.NPC)
  SetUnitPos(0, local1.x + 0.3, local1.y, local1.z + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.NPC, 1)
  MoveCameraBetween(0, local1.NPC, 1)
  WaitMoveCamera()
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartAutoEmotion(0, 2, 1)
  WaitTime(1)
  SetMes(5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.NPC)
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(637)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
