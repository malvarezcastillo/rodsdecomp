Fadeout(false, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function PlacePartyNearHero() -- lines 1013-1075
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
  LoadMesData("d0217.msg")
  HideParty(1, true)
  HideParty(2, true)
  local1.rusifi = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(1, 19)
  EventCameraMode()
  SetCameraPos(8.75, 0.0078, -11.55)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(0, 0)
  SetUnitDir(local1.rusifi, 0)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitPos(0, 7.6, 0.0078, -11.5)
  SetUnitPos(local1.HEROINE, 8, 0.0078, -11.7)
  SetUnitPos(local1.rusifi, 7.8, 0.0078, -11.5)
  Fadein(true, false, 60)
  MoveCamera(100, 7.6, 0.0078, -11.55)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.HEROINE, 0.4)
  SetEventMoveSpeedRate(local1.rusifi, 0.4)
  MoveUnit(local1.HEROINE, 7.85, 0.0078, -11.2)
  WaitTime(0.3)
  MoveUnit(0, 7.35, 0.0078, -11)
  MoveUnit(local1.rusifi, 7.6, 0.0078, -11.5)
  WaitMoveUnit(local1.HEROINE)
  WaitTime(1)
  SetUnitDir(local1.rusifi, 3)
  WaitTime(0.5)
  SetUnitDir(local1.rusifi, 2)
  WaitTime(0.5)
  SetUnitDir(local1.rusifi, 3)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(30, 0, 0, 0.2, true)
  WaitTime(0.5)
  StartEmotion(0, 10)
  SetUnitDir(0, 2)
  StartEmotion(local1.HEROINE, 10)
  SetUnitDir(local1.HEROINE, 3)
  WaitTime(1.5)
  EndEmotion(0)
  EndEmotion(local1.HEROINE)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveCamera(30, 0, 0, -0.15, true)
  SetUnitDir(local1.rusifi, 0)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 5)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  WaitTime(0.5)
  MoveCamera(50, 0.05, 0, -0.075, true)
  SetUnitMotion(0, 0)
  SetUnitFixMotionFlag(0, false)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  local1.cnt = 50
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z - 0.003
    SetUnitPos(0, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  WaitTime(1)
  MoveCamera(50, 0.05, 0, -0.075, true)
  SetUnitMotion(local1.rusifi, 0)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.cnt = 50
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z - 0.003
    SetUnitPos(local1.rusifi, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.rusifi, 1)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(1)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(1)
  SetUnitDir(local1.rusifi, 2)
  StartEmotion(local1.rusifi, 2)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  SetEventMoveSpeedRate(0, 1)
  MoveUnit(0, 0.11, 0, -0.11, true)
  StartEmotion(0, 7, 96, true)
  WaitTime(0.3)
  SetMes(5)
  WaitTime(0.5)
  MoveCamera(20, 0.05, 0, -0.05, true)
  StartEmotion(local1.rusifi, 15, 96, false)
  SetUnitDir(local1.rusifi, 0)
  SetUnitMotion(local1.rusifi, 0)
  SetUnitFixMotionFlag(local1.rusifi, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x + 0.005
    local1.z = local1.z - 0.005
    SetUnitPos(local1.rusifi, local1.x, 0.0078, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.rusifi, 1)
  SetUnitFixMotionFlag(local1.rusifi, false)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  EndEmotion(0)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCamera(30, 0.1, 0, -0.1, true)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.rusifi, 15, 96, false)
  SetUnitDir(local1.rusifi, 3)
  WaitTime(0.4)
  SetUnitDir(local1.rusifi, 2)
  WaitTime(0.4)
  SetUnitDir(local1.rusifi, 3)
  WaitTime(0.4)
  SetUnitDir(local1.rusifi, 0)
  WaitTime(0.4)
  SetMes(9)
  WaitTime(0.5)
  EndEmotion(local1.rusifi)
  WaitTime(0.5)
  MoveCamera(30, -0.2, 0, 0.2, true)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  StartEmotion(0, 7)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  EndEmotion(0)
  ClearTalkInfo()
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.rusifi)
  SetEventMoveSpeedRate(0, 0.7)
  MoveUnit(0, -0.9, 0, 1.2, true)
  SetMes(11)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(0.5)
  MoveUnit(local1.HEROINE, -1, 0, 1.2, true)
  SetMes(12)
  WaitTime(0.5)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.rusifi)
  ChangeCameraDist(100, 100)
  MoveCamera(100, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  StartEmotion(local1.rusifi, 10)
  WaitTime(1.5)
  EndEmotion(local1.rusifi)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetUnitDir(local1.rusifi, 2)
  WaitTime(1)
  SetMes(14)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  PartyIn(0, 0)
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  SetUnitPos(0, 7.3, 0.0078, -10.5)
  PlacePartyNearHero()
  UnloadUnit(local1.rusifi)
  UnloadUnit(local1.HEROINE)
  WaitCameraDist()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  OffGameFlag(4000)
  OnGameFlag(33)
  Fadein(true, true, 60)
  WaitFade()
end
