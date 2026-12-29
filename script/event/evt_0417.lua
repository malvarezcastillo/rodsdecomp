do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1053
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

  local1.camera = GetCameraDist()
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  Fadeout(true, true, 0, 60)
  WaitFrame(30)
  DeleteAllEnemy()
  WaitFade()
  ChangeCameraDist(130)
  HideParty(1, true)
  HideParty(2, true)
  local1.HURIONI = LoadUnit(19, 70)
  local1.ARI1 = LoadUnit(19, 12)
  local1.ARI2 = LoadUnit(19, 12)
  SetUnitPos(local1.HURIONI, 6.5, 0.0078, -5.5)
  SetUnitPos(local1.ARI1, 7.3, 0.0078, -3.5)
  SetUnitPos(local1.ARI2, 7.5, 0.0078, -3.3)
  SetUnitDir(local1.HURIONI, 1)
  SetUnitDir(local1.ARI1, 1)
  SetUnitDir(local1.ARI2, 3)
  SetUnitScriptFile(local1.HURIONI, "/script/event/evt_0418.lbn")
  LoadMesData("d0417.msg")
  local1.HEROINE = LoadUnit(1, 66)
  local1.LICIRU = LoadUnit(4, 19)
  SetUnitPos(0, 3.3, 0.0078, -4)
  SetUnitPos(local1.HEROINE, 3, 0.0078, -4.25)
  SetUnitPos(local1.LICIRU, 3.5, 0.0078, -4.5)
  SetUnitDir(0, 2)
  SetUnitDir(local1.HEROINE, 2)
  SetUnitDir(local1.LICIRU, 2)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  EventCameraMode()
  SetCameraPos(1.25, 0.0078, -4.5)
  CharCameraMode(local1.HURIONI)
  Fadein(true, false, 60)
  WaitTime(2)
  StartAutoEmotion(local1.HURIONI, 6, 1, 120)
  PlaySe(53)
  MoveUnit(local1.HURIONI, 0.7, 0, 1.7, true)
  WaitTime(2)
  StartAutoEmotion(local1.ARI2, 19, 1, 50)
  PlaySe(52)
  WaitTime(1)
  StartAutoEmotion(local1.ARI1, 1, 1, 50)
  PlaySe(54)
  MoveUnit(local1.ARI2, -2, 0, 0.5, true)
  WaitMoveUnit(local1.HURIONI)
  WaitTime(0.5)
  SetUnitDir(local1.ARI1, 0)
  PlaySe(72)
  SetUnitMotion(local1.HURIONI, 3)
  SetUnitFixMotionFlag(local1.HURIONI, false)
  WaitTime(0.5)
  SetUnitPos(local1.ARI1, 7.3, 0.5078, -13.5)
  WaitTime(1)
  SetUnitDir(local1.HURIONI, 0)
  WaitTime(0.5)
  StartAutoEmotion(local1.HURIONI, 4, 1, 120)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HURIONI)
  EventCameraMode()
  SetCameraPos(local1.x, local1.y, local1.z + -0.25)
  SetUnitDir(0, 1)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.LICIRU, 1)
  MoveCamera(40, 3.25, 0.0078, -4.5)
  WaitMoveCamera()
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  StartAutoEmotion(local1.HEROINE, 5, 1)
  StartAutoEmotion(local1.LICIRU, 0, 1)
  PlaySe(55)
  WaitFrame(1)
  PlaySe(41)
  SetMes(3)
  WaitTime(1)
  SetUnitDir(local1.LICIRU, 0)
  WaitTime(0.5)
  SetMes(0)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  SetMes(4)
  WaitTime(0.5)
  SetUnitDir(local1.LICIRU, 1)
  SetMes(6)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  StartAutoEmotion(0, 0, 1, 96, true)
  SetMes(5)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 28, 2)
  WaitTime(0.5)
  PlayBgm(27)
  SetMes(1)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(0.5)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.ARI1)
  UnloadUnit(local1.ARI2)
  HideParty(1, false)
  HideParty(2, false)
  UnloadMesData()
  local1.dir = GetUnitDir(0)
  PartyIn(0, 0)
  SetUnitDir(0, local1.dir)
  PlacePartyNearHero()
  SetFieldBgmNo(27)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  OnGameFlag(16)
  OffGameFlag(4000)
  Fadein(true, true, 60)
  WaitFade()
end
