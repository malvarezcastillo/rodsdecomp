local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5
MapInfo.Camera.Z0 = -5.2
MapInfo.Camera.X1 = 5
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.5,
  Y0 = -2.5,
  Z0 = -5.1,
  X1 = -2,
  Y1 = 2.5,
  Z1 = -5.3,
  Action = 0,
  MapType = 16,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.1,
  Y0 = -2.5,
  Z0 = -1.5,
  X1 = -5.3,
  Y1 = 2.5,
  Z1 = 3.5,
  Action = 0,
  MapType = 16,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.1,
  Y0 = -2.5,
  Z0 = -3.5,
  X1 = 5.3,
  Y1 = 2.5,
  Z1 = 0,
  Action = 0,
  MapType = 16,
  MapNo = 5,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
if CheckGameFlag(580) == true and CheckGameFlag(581) == false then
  RegistFieldStartScript("/script/sub00/sub_0028g.lbn")
end
local1 = 1
MapInfo.PopPos[local1] = {
  X = 3.3767,
  Y = 1.0078,
  Z = -0.9906999999999999
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 3.5647,
  Y = 1.0078,
  Z = 2.0171
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 0.9404,
  Y = 1.0078,
  Z = -1.5823
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.6575,
  Y = 1.0078,
  Z = 0.7676
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.7339,
  Y = 1.0078,
  Z = 1.04
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.2583,
  Y = 1.0078,
  Z = -0.2444
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 63}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 45}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(6)
