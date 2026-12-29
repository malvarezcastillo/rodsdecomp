MoveUnit(0, 0.05, 0, 0, true)
Fadeout(true, true, 0, 30)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1009-1071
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

  local function MoveCameraToUnit(unit, duration) -- lines 1083-1087
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1091-1103
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1109-1115
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  OnGameFlag(4001)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  LoadMesData("d0228.msg")
  DispExtraCharacter(false)
  local1.HEROINE = LoadUnit(20, 66)
  local1.rusifi = LoadUnit(2, 1, 0)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  if local1.z > 7 then
    local1.x, local1.y, local1.z = -0.3, 0.0078, 8.3
    SetCameraPos(local1.x - 0.2, local1.y, local1.z + -0.25 - 0.15)
    SetUnitPos(local1.HEROINE, local1.x - 0.7, local1.y, local1.z - 0.2)
    SetUnitPos(local1.rusifi, local1.x - 0.5, local1.y, local1.z - 0.4)
    SetUnitDir(local1.HEROINE, 1)
    SetUnitDir(local1.rusifi, 1)
    SetUnitDir(0, 1)
  else
    local1.x, local1.y, local1.z = -0.3, 0.0078, 3.2
    SetCameraPos(local1.x - 0.2, local1.y, local1.z + -0.25 + 0.15)
    SetUnitPos(local1.HEROINE, local1.x - 0.7, local1.y, local1.z + 0.2)
    SetUnitPos(local1.rusifi, local1.x - 0.5, local1.y, local1.z + 0.4)
    SetUnitDir(local1.HEROINE, 2)
    SetUnitDir(local1.rusifi, 2)
    SetUnitDir(0, 2)
  end
  SetUnitPos(0, local1.x, local1.y, local1.z)
  EventCameraMode()
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  Fadein(true, false, 30)
  WaitFade()
  SetEventMoveSpeedRate(0, 0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  if local1.z > 7 then
    StartEmotion(0, 15)
    SetUnitDir(0, 3)
    WaitTime(0.5)
    WaitTime(0.5)
    MoveUnit(0, -0.3, 0, -0.2, true)
    WaitMoveUnit(0)
    EndEmotion(0)
  else
    StartEmotion(0, 15)
    SetUnitDir(0, 0)
    WaitTime(0.5)
    WaitTime(0.5)
    MoveUnit(0, -0.3, 0, 0.2, true)
    WaitMoveUnit(0)
    EndEmotion(0)
  end
  WaitTime(0.5)
  Fadeout(true, false, 0, 30)
  WaitFade()
  UnloadMesData()
  PartyIn(0, 0)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  HideParty(1, false)
  HideParty(2, false)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.rusifi)
  PlacePartyNearHero()
  DispExtraCharacter(true)
  Fadein(true, true, 30)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
