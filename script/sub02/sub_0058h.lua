do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1001-1057
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  Fadeout(true, true, 0, 60)
  WaitFade()
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  HideParty(1, true)
  HideParty(2, true)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.VISERUK = LoadUnit(3, 5)
  SetUnitPos(0, 0, 0.0078, -0.8)
  SetUnitPos(local1.RUCIFY, -0.3, 0.0078, -0.30000000000000004)
  SetUnitPos(local1.VISERUK, 0.3, 0.0078, -0.30000000000000004)
  SetUnitDir(0, 5)
  SetUnitDir(local1.RUCIFY, 1)
  SetUnitDir(local1.VISERUK, 0)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(0)
  SetCameraPos(local2, local3, local4)
  LoadMesData("s0058.msg")
  ChangeCameraDist(130)
  DispMapModel(1, false)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  ShakeCamera(-1, 0.3)
  DispMapModel(1, false)
  PlaySe(41)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  Fadeout(true, false, 1, 20)
  WaitFade()
  PlaySe(82)
  WaitTime(1)
  ShakeCamera(0, 0)
  DispMapModel(1, true)
  Fadein(true, false, 60)
  WaitFade()
  StartAutoEmotion(local1.RUCIFY, 0, 1)
  PlaySe(41)
  SetUnitDir(local1.RUCIFY, 2)
  WaitTime(1)
  SetMes(20)
  WaitTime(0.5)
  PlayBgm(5)
  SetFieldBgmNo(5)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  PlaySe(41)
  SetUnitDir(0, 4)
  SetUnitDir(local1.VISERUK, 3)
  WaitTime(1)
  MoveCamera(30, 0, 0, -1, true)
  WaitTime(3)
  MoveCamera(30, 0, 0, 1, true)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  ChangeCameraDist(camera) -- Original bug: camera is nil
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.RUCIFY)
  OffGameFlag(4001)
  OffGameFlag(4004)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  HideParty(1, false)
  HideParty(2, false)
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  CharCameraMode(0)
  OnGameFlag(1104)
  Fadein(true, true, 60)
  WaitFade()
end
