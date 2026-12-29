if GetQuestID() ~= -1 and GetQuestID() ~= 91 then
  ChangeScript("/script/sub04/sub_0091d.lbn")
  return
elseif CheckGameFlag(1833) == true then
  ChangeScript("/script/sub04/sub_0091d.lbn")
  return
elseif CheckGameFlag(1833) == false then
  ChangeScript("/script/sub04/sub_0091e.lbn")
  return
end
