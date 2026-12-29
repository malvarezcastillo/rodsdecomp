OnGameFlag(4015)
DeleteAllEnemy()
do
  local local1 = {}

  local function JumpUnit(unit, height) -- lines 995-1006
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1008-1010
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1012-1018
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1021-1052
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

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  LoadMesData("d0305.msg")
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.HEROINE = LoadUnit(20, 66)
  local1.rusifi = LoadUnit(2, 1, 0)
  local1.VISERUK = LoadUnit(3, 5, 0)
  local1.OTTAL = LoadUnit(20, 56, 0)
  local1.RUGERU = LoadUnit(20, 55, 0)
  local1.NPC1 = LoadUnit(21, 10, 16, 7, 0)
  local1.NPC2 = LoadUnit(21, 22, 26, 13, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("オッタル ", "Attar　", "Attar　", local1.OTTAL)
  RegistTalkInfoL("ルゲール ", "Lughill　", "Lughill　", local1.RUGERU)
  local1.x, local1.y, local1.z = -7.9, 0.0078, 9.4
  SetUnitPos(0, local1.x - 0.5, local1.y, local1.z + 0.5)
  SetUnitPos(local1.HEROINE, local1.x - 0.25 - 0.4, local1.y, local1.z + 0.1 + 0.6)
  SetUnitPos(local1.rusifi, local1.x + 0.1 - 0.6, local1.y, local1.z + 0.4 + 0.4)
  SetUnitPos(local1.VISERUK, local1.x - 0.2, local1.y, local1.z - 0.6)
  SetUnitPos(local1.OTTAL, local1.x + 0.55, local1.y, local1.z - 0.35)
  SetUnitPos(local1.RUGERU, local1.x + 0.3, local1.y, local1.z - 0.5)
  SetUnitPos(local1.NPC1, local1.x + 0.5, local1.y, local1.z + 0.2)
  SetUnitPos(local1.NPC2, local1.x - 0.35, local1.y, local1.z - 0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.rusifi, 2)
  SetUnitDir(local1.VISERUK, 1)
  SetUnitDir(local1.OTTAL, 0)
  SetUnitDir(local1.RUGERU, 0)
  SetUnitDir(local1.NPC1, 3)
  SetUnitDir(local1.NPC2, 1)
  EventCameraMode()
  SetCameraPos(-10.5, 0.0078, 4.2)
  MoveCamera(390, -10.5, 0.0078, 6.2)
  Fadein(true, false, 60)
  WaitFade()
  Set2DEffect(true, 1)
  WaitFrame(240)
  Set2DEffect(true, 4)
  WaitFrame(60)
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeCameraDist(170, 1)
  WaitCameraDist()
  SetCameraPos(local1.x + 0.15, local1.y, local1.z - 1)
  Fadein(true, false, 30)
  MoveCamera(120, local1.x + 0.15, local1.y, local1.z - 0.25 + -0.25)
  SetUnitDir(local1.VISERUK, 0)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.5)
  SetEventMoveSpeedRate(local1.rusifi, 0.5)
  MoveUnit(0, local1.x, local1.y, local1.z)
  MoveUnit(local1.HEROINE, local1.x - 0.25, local1.y, local1.z + 0.1)
  MoveUnit(local1.rusifi, local1.x + 0.1, local1.y, local1.z + 0.4)
  WaitFrame(60)
  SetUnitDir(local1.VISERUK, 1)
  WaitFrame(90)
  Fadeout(true, false, 0, 30)
  WaitFade()
  ChangeCameraDist(130, 1)
  WaitFrame(1)
  Fadein(true, false, 30)
  WaitFade()
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUGERU)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25 + 0.1)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1, 96, true)
  MoveCameraToUnit(0, 20)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(2)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.RUGERU, 30)
  MoveUnit(local1.RUGERU, -0.11, 0, 0.11, true)
  WaitMoveUnit(local1.RUGERU)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUGERU)
  CreateEffect(local1.x, local1.y + 0, local1.z, 2, 245)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 100)
  StartEmotion(0, 10, 96, false)
  StartEmotion(local1.rusifi, 10, 96, false)
  StartEmotion(local1.NPC2, 10, 96, false)
  StartEmotion(local1.NPC1, 10, 96, false)
  PlaySe(55)
  WaitTime(1.5)
  EndEmotion(0)
  EndEmotion(local1.rusifi)
  EndEmotion(local1.NPC2)
  EndEmotion(local1.NPC1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  MoveCameraToUnit(local1.RUGERU, 20)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.OTTAL, 15, 96, false)
  StartEmotion(local1.RUGERU, 7, 96, true)
  WaitTime(0.5)
  JumpUnit(local1.RUGERU, 0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMesAsync(7)
  JumpUnit(local1.OTTAL, 0.5)
  WaitMes()
  WaitTime(0.5)
  EndEmotion(local1.RUGERU)
  EndEmotion(local1.OTTAL)
  SetMes(8)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.2)
  SetUnitDir(0, 0)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.rusifi, 3)
  WaitTime(0.5)
  MoveCameraBetween(local1.HEROINE, local1.rusifi, 100)
  SetEventMoveSpeedRate(local1.VISERUK, 0.4)
  SetEventMoveSpeedRate(local1.NPC1, 0.4)
  SetEventMoveSpeedRate(local1.NPC2, 0.4)
  MoveUnit(local1.NPC1, 0.8, 0, -0.3, true)
  WaitTime(0.3)
  MoveUnit(local1.NPC2, -0.5, 0, -0.8, true)
  WaitTime(0.5)
  MoveUnit(local1.VISERUK, -0.3, 0, -0.8, true)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(0, 5, 96, false)
  PlaySe(55)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  EndEmotion(0)
  StartAutoEmotion(local1.rusifi, 36, 1, 96, false)
  PlaySe(55)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetMes(12)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetGameProgress(303)
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.NPC1)
  UnloadUnit(local1.NPC2)
  UnloadUnit(local1.OTTAL)
  UnloadUnit(local1.RUGERU)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  PartyIn(0, 0)
  CharCameraMode(0)
  SetMainQuestID(17)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
  OffGameFlag(4001)
end
